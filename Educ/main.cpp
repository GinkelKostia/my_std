#include <iostream>
#include <future>
#include "map.h"
//#define NDEBUG

#include "WinSock.h"
#include "Socket.h"

using std::string;
using std::stringstream;

bool socket_thread(std::reference_wrapper<Socket> sock) {
	Socket& socket{ sock.get() };
	stringstream sstream{ socket.Receive() };
	string msg = sstream.str();
	cout << msg << endl;
	/*while (sstream.rdbuf()->in_avail() > 0 && socket.isValid()) {
		string msg = sstream.str();
		cout << msg << endl;
		sstream = socket.Receive();
	}*/

	return true;
}

int main() {
	/*WSWrapper wrapper;

	Socket sock("127.0.0.1", "65000", AI_PASSIVE);
	sock.Bind();

	sock.Listen(5);

	Socket temp_sock = sock.Accept();
	std::async(std::launch::async, socket_thread, std::ref(temp_sock));*/
	//stringstream data = temp_sock.Receive();
	//cout << data.str() << endl;

	Map<int, int> map{};
	map.insert(1,1);
	map.insert(2, 1);
	map.insert(0, 1);
	map.insert(3, 1);
	map.print(map.head);
}