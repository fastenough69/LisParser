#include <iostream>
#include <fstream>
#include <string>

#include "Request/AvitoRequest.hpp"

int main(int argc, char* argv[]) {
	std::cout << "My strong parser\n";
	std::cout << Req::make_req("https://www.avito.ru/", "yaroslavl/mototsikly_i_mototehnika/mototsikly-ASgBAgICAUQ80k0?cd=1&radius=200&s=104&searchRadius=200") << std::endl;
	return 0;
}