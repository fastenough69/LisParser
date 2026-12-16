#include <iostream>
#include <fstream>
#include <string>

#include <html.hpp>

#include <boost/asio.hpp>

int main(int argc, char* argv[]) {
	std::cout << "My strong parser\n";

	std::ifstream fread;
	fread.open("C:\\Users\\lisen\\OneDrive\\Рабочий стол\\BigAvitoParser\\temp\\index.html", std::ios::in);
	if (!fread.is_open()) {
		std::cerr << "Error open file\n";
	}

	std::string buff, res;
	
	while (!fread.eof()) {
		std::getline(fread, buff);
		res += buff;
	}
	
	html::parser p;
	html::node_ptr node = p.parse(res);
	for (auto& n : *(node->at(2))) {
		std::cout << n->to_html() << std::endl;
	}
	
	fread.close();
	return 0;
}