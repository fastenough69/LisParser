#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <chrono>

#include "Request/AvitoRequest.hpp"

#ifdef WIN32

int main(int argc, char* argv[]) {
	std::cout << "My strong parser\n";
	for (int i{}; i < 10; i++) {
		std::cout << Req::make_req("www.avito.ru", "/yaroslavl/mototsikly_i_mototehnika/mototsikly-ASgBAgICAUQ80k0?cd=1&radius=200&s=104&searchRadius=200") << std::endl;
		Sleep((DWORD)5000);
	}
	return 0;
}
#endif