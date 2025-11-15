 C++ Multi-Client Chat + Telegram Bot Integration
Real-time chat server built with C++ (WinSock), Python bridge, and Telegram Bot API

This project is a full real-time chat system that connects:

 C++ Multi-Client Chat Server (WinSock)

 C++ Chat Client

 Telegram Bot

 Python Bridge (server ↔ bot)

So users can chat from Telegram AND from C++ clients at the same time.

 Features
* Multi-client C++ chat server

Built using WinSock

Handles multiple clients using threads

Broadcasts messages to all connected users

 *Telegram chat integration

Send Telegram messages → all C++ clients receive

Messages from C++ clients → appear instantly on Telegram

Works in real time

*Python message bridge

Connects to C++ server via TCP

Relays messages to Telegram

Listens to server broadcasts

*Cross-platform structure

Server & client in pure C++

Bridge bot in Python

Works on Windows 10/11

 Tech Stack
Layer	Technology
Server	C++ (WinSock2), Threads
Client	C++ (WinSock2)
Bot	Telegram Bot API
Bridge	Python, threading
Tools	MSYS2 + MinGW-w64, VS Code


 Project Structure
cpp-telegram-chat/
│
├── server/               # C++ chat server
├── client/               # C++ chat client
├── bridge/               # Python ↔ Telegram ↔ C++ bridge
├── screenshots/
└── README.md

 How It Works
Telegram User
     ↓
Telegram Bot (Python)
     ↓
 Python TCP Socket
     ↓
C++ Chat Server
     ↓
 All C++ Clients


and reverse messages flow back to Telegram.

 Usage
1️Start the C++ Server
cd server
g++ server.cpp -lws2_32 -o server.exe
./server.exe

2️ Start a C++ Client
cd client
g++ client.cpp -lws2_32 -o client.exe
./client.exe

3️ Add your Telegram Bot Token

In bridge/telegram_bridge.py:

BOT_TOKEN = "YOUR_TELEGRAM_BOT_TOKEN"

4️ Start Python Bridge
cd bridge
pip install -r requirements.txt
python telegram_bridge.py

5️ Chat from Telegram

Open your bot → send /start

Now everything is connected.

🖼 Screenshots
Server	Client	Telegram

	
	
Author

Rishab (JIX) — C++ Dev & Student Building Professional-Level Projects
Feel free to * star the repo!