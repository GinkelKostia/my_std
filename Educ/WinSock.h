#pragma once

#pragma comment(lib, "WS2_32.lib")

#include <WinSock2.h>
#include <iostream>

using ssize_t = SSIZE_T;
using std::cout;
using std::endl;

class WSWrapper {
public:
	WSWrapper() {
		WSAData data;
		if (WSAStartup(MAKEWORD(2, 2), &data) != 0) exit(1);

		#ifndef NDEBUG
			cout << "WSA Started!" << endl;
		#endif 

	}
	~WSWrapper() 
	{ 
		WSACleanup(); 
		#ifndef NDEBUG 
			cout << "WSA Closed." << endl; 
		#endif 
	}
};
