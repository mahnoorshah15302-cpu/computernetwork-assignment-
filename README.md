CN Assignment 01 — Network Programming in C++

Course: Computer Networks
Assignment: 01 — Network Programming in C++ (Lab Manual, Tutorials 1–9 + Chat System capstone)
Term: Fall 2026
Name: Mahnoon Shah
Roll No.: 250201092
Build environment: Linux (Ubuntu), g++ 13 with C++17
What this assignment contains

The lab manual builds one skill per tutorial and ends with a complete multi-user program.
Every program below was written, compiled, run and tested, and the output of each run is saved
as a screenshot in screenshots/.
Assignment task	Marks	Status
1. Run all examples of the various servers/clients coded in C++ (Linux g++) and save screenshots of every output	4	✅ Done — 56 screenshots
2. Attempt the assignment related to the multi-chat system	5	✅ Done — chat_server.cpp + chat_client.cpp
3. Upload the assignment code/report on a public GitHub repo	1	✅ This repository
Bonus: develop a script or code that crashes the daytime or web server	—	⬜ Not attempted

A full write-up with a description of all 56 screenshots is in
CN Assignment 01 - report.docx.
Repository structure

text

CN-Assignment-01/
├── src/                 # all C++ sources from the manual
├── screenshots/         # 56 screenshots, numbered in run order
├── report/              # final report (.docx) with descriptions
├── docs/                # screenshot descriptions as plain markdown
├── .gitignore
├── LICENSE
└── README.md

Programs in this assignment
#	Tutorial	Program	Port	Test tool
1	Setup	hello.cpp — compiler check	—	—
2	Tutorial 1	daytime_server.cpp — basic server cycle	1313	nc, telnet
3	Tutorial 2	daytime_client.cpp — getaddrinfo + connect	1313	—
4	Tutorial 3	net.hpp / net.cpp — portable socket layer	—	—
5	Tutorial 3	daytime_server2.cpp, daytime_client2.cpp — rebuilt on net.hpp	1313	—
6	Tutorial 4	echo_server.cpp, echo_client.cpp — read/write on one connection	5000	nc
7	Tutorial 5	web_server.cpp — HTTP, files, safe paths	8080	browser, curl, nc
8	Tutorial 6	framed_server.cpp, framed_client.cpp — length-prefixed framing	7000	own client
9	Tutorial 9	framed_poll_server.cpp — poll() multiplexing	7001	own client
10	Tutorial 8	thread_echo_server.cpp — thread per client	5001	nc
11	Tutorial 8	thread_server.cpp — thread-safe logging (mutex + atomic)	5001	nc
12	Assignment	chat_server.cpp, chat_client.cpp — multi-user chat	6000	nc, own client
How to build and run (Linux)

Bash

# compile everything
g++ -std=c++17 -Wall -Wextra -o daytime_server daytime_server.cpp
g++ -std=c++17 -Wall -Wextra -o daytime_client daytime_client.cpp
g++ -std=c++17 -Wall -Wextra -o echo_server    echo_server.cpp
g++ -std=c++17 -Wall -Wextra -o echo_client    echo_client.cpp
g++ -std=c++17 -Wall -Wextra -o web_server     web_server.cpp
g++ -std=c++17 -Wall -Wextra -o framed_server  framed_server.cpp
g++ -std=c++17 -Wall -Wextra -o framed_client  framed_client.cpp
g++ -std=c++17 -Wall -Wextra -o framed_poll_server framed_poll_server.cpp
g++ -std=c++17 -Wall -Wextra -pthread -o thread_echo_server thread_echo_server.cpp
g++ -std=c++17 -Wall -Wextra -pthread -o thread_server      thread_server.cpp
g++ -std=c++17 -Wall -Wextra -pthread -o chat_server        chat_server.cpp
g++ -std=c++17 -Wall -Wextra -pthread -o chat_client        chat_client.cpp

Run each program in one terminal and test it from a second terminal:

Bash

# daytime
./daytime_server 1313          # terminal 1
nc 127.0.0.1 1313              # terminal 2 -> prints the date/time
./daytime_client 127.0.0.1 1313

# echo
./echo_server 5000
./echo_client 127.0.0.1 5000

# web server
mkdir -p www                   # add index.html, about.html, style.css
./web_server 8080 www
curl -i http://localhost:8080/

# framing
./framed_server 7000
./framed_client 127.0.0.1 7000

# threads
./thread_echo_server 5001
nc 127.0.0.1 5001

# chat system
./chat_server 6000
./chat_client 127.0.0.1 6000   # run several clients at once

Notes for Windows

The sources are portable — net.hpp selects Winsock on Windows and POSIX sockets on Linux,
so the same .cpp files build unchanged.

    MSVC: create an empty project per program, set the C++ standard to /std:c++17,
    set Additional Include Directories to the folder holding net.hpp, and link ws2_32.lib.
    MinGW: g++ -std=c++17 -Wall -Wextra -o chat_server.exe chat_server.cpp -lws2_32
    Windows-only differences are already handled in net.hpp: WSAStartup/WSACleanup,
    closesocket, WSAGetLastError, and the SOCKET type instead of int.

Screenshots index
File	Shows
01	Toolchain check — hello.cpp prints "C++ works on Linux"
02–06	Daytime server built, started on 1313, tested with nc, client ports logged
07–08	Daytime client run; error 111 (ECONNREFUSED) when the server is down; server restarted
09–13	net.hpp portable layer, refactor build, and the daytime pair rebuilt on it
14–18	Echo server/client, build, and a full "hello" round trip
19–25	Web server sources, www/ pages, and the pages rendered in a browser
26–29	curl reports 200 OK; ../ blocked with 403; %2e%2e gives 404; raw HTTP via nc
30–34	Length-prefixed framing server/client, including a 0-byte frame
35–37	poll()-based multiplexed framed server on 7001
38–42	Thread-per-client echo server, two clients connected at once
43–46	Thread-safe server with mutex and an active-client counter
47–48	Web server request log and a raw socket connect
49–56	Chat system: server, client, nicknames, /who, /quit, fragmented input, broadcast
Key things learned

    The server cycle is always socket → bind → listen → accept → send/recv → close.
    TCP is a byte stream, not a message stream — framing with a length prefix is the fix,
    and it must also handle partial reads and 0-byte payloads.
    Never trust a client path: ../ and %2e%2e must both be rejected (403 / 404).
    One thread per client works but does not scale; a poll()/select() loop handles many
    clients in one thread, at the cost of buffering state per client.
    Shared state across threads needs a mutex for output and std::atomic for counters.
    Wrapping both socket APIs in net.hpp means one source file builds on Linux and Windows.

Test tools used

g++ (C++17), nc (netcat), curl, printf, and a web browser (localhost:8080).
License

MIT — see
LICENSE.
