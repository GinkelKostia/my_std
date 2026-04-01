#pragma once

#include <WS2tcpip.h>
#include <string>
#include <sstream>
#include <cassert>
#include <iostream>

using c_string_ref = const std::string&;
using c_addrinfo_ref = const addrinfo&;
using std::cout;
using std::endl;
class Socket {
private:
	SOCKET m_socket{ static_cast<SOCKET>(0xFFFFFF) };
	addrinfo* serverInfo{ nullptr };
	sockaddr_storage m_acceptedStorage{};
	socklen_t m_acceptedStorageLength{ sizeof(m_acceptedStorage) };

	void CreateSocket(c_string_ref web, c_string_ref port, c_addrinfo_ref info) {
		getaddrinfo(web.c_str(), port.c_str(), &info, &serverInfo);
		if (!serverInfo) {
			#ifndef NDEBUG
				cout << "ServerInfo is nullptr!" << endl;
			#endif
			return;
		}


		m_socket = socket(serverInfo->ai_family, serverInfo->ai_socktype, serverInfo->ai_protocol);
		#ifndef NDEBUG
			cout << "Socket is created!" << endl;
		#endif
	}

	Socket(SOCKET sock, sockaddr_storage&& storage) : m_socket(sock), m_acceptedStorage(storage) {}
public:
	Socket(c_string_ref port) {
		std::stringstream stream{ port };
		int portVal{};
		stream >> portVal;
		//assert(portVal < 1024);

		addrinfo hints{};
		hints.ai_family = AF_UNSPEC;
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_flags = AI_PASSIVE;

		CreateSocket(std::string{}, port, hints);
	}
	Socket(c_string_ref web_addr, c_string_ref port) {
		addrinfo hints{};
		hints.ai_family = AF_UNSPEC;
		hints.ai_socktype = SOCK_STREAM;
		
		CreateSocket(web_addr, port, hints);
	}
	Socket(c_string_ref web_addr, c_string_ref port, int flags) {
		addrinfo hints{};
		hints.ai_family = AF_UNSPEC;
		hints.ai_socktype = SOCK_STREAM;
		hints.ai_flags = flags;
		CreateSocket(web_addr, port, hints);
	}
	Socket(c_string_ref web_addr, c_string_ref port, c_addrinfo_ref hints) {
		CreateSocket(web_addr, port, hints);
	}
	~Socket() { Close(); }
	void Close() {
		if (m_socket == -1) {
			#ifndef NDEBUG
				cout << "Socket is closed already!" << endl;
			#endif
			return;
		}
		closesocket(m_socket);
		#ifndef NDEBUG
			cout << "Socket closed." << endl;
		#endif
		m_socket = -1;
		freeaddrinfo(serverInfo);
	}
	int Connect() {
		int success = connect(m_socket, serverInfo->ai_addr, serverInfo->ai_addrlen);

		#ifndef NDEBUG
			if (success == -1) cout << "Connection is failed!" << endl;
			else cout << "Connection is successful!" << endl;
		#endif
		return success;
	}
	int Bind() {
		int success = ::bind(m_socket, serverInfo->ai_addr, serverInfo->ai_addrlen);

		#ifndef NDEBUG
			if (success == -1) cout << "Binding is failed!" << endl;
			else cout << "Binding is successful!" << endl;
		#endif

		return success;
	}
	int Listen(int sz) {
		int success = listen(m_socket, sz);
		#ifndef NDEBUG
			if (success == -1) cout << "Listening is failed!" << endl;
			else cout << "Listening is successful!" << endl;
		#endif
		return success;
	}
	int Send(std::stringstream data) {
		std::string buf{ data.str() };
		ssize_t success = send(m_socket, buf.c_str(), buf.length(),0);

		#ifndef NDEBUG
			if (success == -1) cout << "Sending is failed!" << endl;
			else cout << "Sending is successful!" << endl;
		#endif

		return success;
	}
	std::stringstream Receive() {
		const int size{ 1024 };
		char buf[size];
		ssize_t recvData = recv(m_socket, buf, size, 0);

		if (recvData == -1) cout << "Receiving is failed!" << endl;
		else if (recvData == 0) {
			cout << "Socket is closed before!" << endl;
			Close();
			return std::stringstream{};
		}
		else {
			buf[recvData] = '\0';
			cout << "Receiving is successful!" << endl;
		}

		std::stringstream data{ buf };
		return std::move(data);
	}
	Socket Accept() {
		SOCKET sock{ accept(m_socket, reinterpret_cast<sockaddr*>(&m_acceptedStorage), &m_acceptedStorageLength) };

		#ifndef NDEBUG
			if (m_socket == -1) {
				cout << "Accept is failed!" << endl;
			}
			else {
				cout << "Accept is successful!" << endl;
			}
		#endif

		m_acceptedStorageLength = sizeof(m_acceptedStorage);
		return Socket(sock, std::move(m_acceptedStorage));
	}
	bool isValid() { return m_socket != -1; }
};