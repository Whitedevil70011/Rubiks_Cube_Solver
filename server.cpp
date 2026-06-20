/*
 * Rubik's Cube Solver — Lightweight HTTP Server
 * 
 * Accepts POST /solve  with body = 54-char facelet string
 * Returns JSON: {"solution": "R U R' F2 ..."}
 *
 * No OpenCV dependency. Uses Winsock on Windows.
 *
 * Compile:
 *   g++ -std=c++14 -O2 -o solver_server server.cpp Model/RubiksCube.cpp Model/math.cpp PatternDatabases/NibbleArray.cpp PatternDatabases/PatternDatabase.cpp PatternDatabases/CornerPatternDatabase.cpp -lws2_32 -I.
 *
 * Run:
 *   solver_server.exe
 *   (listens on port 8080)
 */

#ifdef _WIN32
  #define _WINSOCK_DEPRECATED_NO_WARNINGS
  #include <winsock2.h>
  #include <ws2tcpip.h>
  #pragma comment(lib, "ws2_32.lib")
  typedef int socklen_t;
#else
  #include <sys/socket.h>
  #include <netinet/in.h>
  #include <unistd.h>
  #define SOCKET int
  #define INVALID_SOCKET -1
  #define SOCKET_ERROR -1
  #define closesocket close
#endif

#include <bits/stdc++.h>
#include "Model/RubiksCube3dArray.cpp"
#include "Solver/IDAstarSolver.h"

using namespace std;

// ─── Map color letter → RubiksCube::Color ───────────────
static RubiksCube::Color charToColor(char c) {
    switch (c) {
        case 'W': return RubiksCube::Color::WHITE;
        case 'G': return RubiksCube::Color::GREEN;
        case 'R': return RubiksCube::Color::RED;
        case 'B': return RubiksCube::Color::BLUE;
        case 'O': return RubiksCube::Color::ORANGE;
        case 'Y': return RubiksCube::Color::YELLOW;
        default:  throw invalid_argument(string("Unknown color: ") + c);
    }
}

// ─── Parse 54-char facelet string into cube ─────────────
static RubiksCube3dArray parseFacelets(const string& facelets) {
    if (facelets.size() != 54)
        throw invalid_argument("Facelet string must be exactly 54 characters");

    RubiksCube3dArray cube;
    for (int face = 0; face < 6; face++) {
        for (int row = 0; row < 3; row++) {
            for (int col = 0; col < 3; col++) {
                int idx = face * 9 + row * 3 + col;
                char c = facelets[idx];
                cube.setColor(static_cast<RubiksCube::Face>(face), row, col, charToColor(c));
            }
        }
    }
    return cube;
}

// ─── Read full HTTP request from socket ─────────────────
static string readRequest(SOCKET sock) {
    string data;
    char buf[4096];
    while (true) {
        int n = recv(sock, buf, sizeof(buf) - 1, 0);
        if (n <= 0) break;
        buf[n] = '\0';
        data += buf;
        // Simple check: if we have the full body
        auto hdrEnd = data.find("\r\n\r\n");
        if (hdrEnd != string::npos) {
            // Check Content-Length
            auto clPos = data.find("Content-Length:");
            if (clPos == string::npos) clPos = data.find("content-length:");
            if (clPos != string::npos) {
                int cl = atoi(data.c_str() + clPos + 15);
                int bodyStart = hdrEnd + 4;
                if ((int)data.size() >= bodyStart + cl) break;
            } else {
                break; // no content-length, assume we have everything
            }
        }
    }
    return data;
}

// ─── Send HTTP response ─────────────────────────────────
static void sendResponse(SOCKET sock, int code, const string& codeText,
                          const string& body, const string& contentType = "application/json") {
    string resp = "HTTP/1.1 " + to_string(code) + " " + codeText + "\r\n"
                  "Content-Type: " + contentType + "\r\n"
                  "Content-Length: " + to_string(body.size()) + "\r\n"
                  "Access-Control-Allow-Origin: *\r\n"
                  "Access-Control-Allow-Methods: POST, GET, OPTIONS\r\n"
                  "Access-Control-Allow-Headers: Content-Type\r\n"
                  "Connection: close\r\n"
                  "\r\n" + body;
    send(sock, resp.c_str(), (int)resp.size(), 0);
}

// ─── Extract HTTP body ──────────────────────────────────
static string extractBody(const string& request) {
    auto pos = request.find("\r\n\r\n");
    if (pos == string::npos) return "";
    return request.substr(pos + 4);
}

// ─── Check if request is OPTIONS (CORS preflight) ──────
static bool isOptions(const string& request) {
    return request.substr(0, 7) == "OPTIONS";
}

// ─── Check if request is POST /solve ────────────────────
static bool isPostSolve(const string& request) {
    return request.substr(0, 11) == "POST /solve";
}

// ─── MAIN ───────────────────────────────────────────────
int main() {
    const int PORT = 8080;

    // ── Load pattern database ───────────────────────────
    string dbFile = "Databases/cornerDepth5V1.txt";
    ifstream dbCheck(dbFile, ios::binary);
    if (!dbCheck.good()) {
        dbFile = "cornerDB.bin";
        dbCheck.close();
        dbCheck.open(dbFile, ios::binary);
        if (!dbCheck.good()) {
            cerr << "Error: corner pattern database not found.\n";
            cerr << "Expected Databases/cornerDepth5V1.txt or cornerDB.bin\n";
            return 1;
        }
    }
    dbCheck.close();
    cout << "Using database: " << dbFile << "\n";

#ifdef _WIN32
    // ── Initialize Winsock ──────────────────────────────
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        cerr << "WSAStartup failed\n";
        return 1;
    }
#endif

    // ── Create socket ───────────────────────────────────
    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock == INVALID_SOCKET) {
        cerr << "Failed to create socket\n";
        return 1;
    }

    // Allow port reuse
    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    // ── Bind ────────────────────────────────────────────
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSock, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cerr << "Bind failed on port " << PORT << "\n";
        closesocket(serverSock);
        return 1;
    }

    // ── Listen ──────────────────────────────────────────
    if (listen(serverSock, 5) == SOCKET_ERROR) {
        cerr << "Listen failed\n";
        closesocket(serverSock);
        return 1;
    }

    cout << "\n===================================\n";
    cout << " Rubik's Cube Solver Server\n";
    cout << " Listening on http://localhost:" << PORT << "\n";
    cout << " POST /solve  body=54-char string\n";
    cout << "===================================\n\n";

    // ── Accept loop ─────────────────────────────────────
    while (true) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        SOCKET clientSock = accept(serverSock, (sockaddr*)&clientAddr, &clientLen);
        if (clientSock == INVALID_SOCKET) continue;

        string request = readRequest(clientSock);
        if (request.empty()) {
            closesocket(clientSock);
            continue;
        }

        // Handle CORS preflight
        if (isOptions(request)) {
            sendResponse(clientSock, 204, "No Content", "");
            closesocket(clientSock);
            continue;
        }

        // Handle POST /solve
        if (isPostSolve(request)) {
            string body = extractBody(request);
            // Trim whitespace
            while (!body.empty() && (body.back() == '\n' || body.back() == '\r' || body.back() == ' '))
                body.pop_back();

            cout << "Received cube: " << body << "\n";

            try {
                RubiksCube3dArray cube = parseFacelets(body);

                if (cube.isSolved()) {
                    string json = "{\"solution\": \"\"}";
                    sendResponse(clientSock, 200, "OK", json);
                    cout << "Cube already solved.\n\n";
                } else {
                    cout << "Solving...\n";
                    IDAstarSolver<RubiksCube3dArray, Hash3d> solver(cube, dbFile);
                    auto moves = solver.solve();

                    string solution = "";
                    for (size_t i = 0; i < moves.size(); i++) {
                        if (i > 0) solution += " ";
                        solution += RubiksCube::getMove(moves[i]);
                    }

                    cout << "Solution: " << solution << " (" << moves.size() << " moves)\n\n";

                    // Escape for JSON (apostrophes in move names are fine in JSON strings)
                    string json = "{\"solution\": \"" + solution + "\"}";
                    sendResponse(clientSock, 200, "OK", json);
                }
            } catch (const exception& e) {
                string errJson = "{\"error\": \"" + string(e.what()) + "\"}";
                sendResponse(clientSock, 400, "Bad Request", errJson);
                cerr << "Error: " << e.what() << "\n\n";
            }
        } else {
            // Unknown route
            string body = "{\"error\": \"Not found. Use POST /solve\"}";
            sendResponse(clientSock, 404, "Not Found", body);
        }

        closesocket(clientSock);
    }

    closesocket(serverSock);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}
