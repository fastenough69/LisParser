#pragma once

#include <iostream>
#include <string>
#include <memory>

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>

namespace beast = boost::beast;
namespace http = beast::http;
namespace net = boost::asio;
using tcp = net::ip::tcp;

namespace Req {
	std::string make_req(const std::string& host, const std::string& options) {
		net::io_context context;
		tcp::resolver resolver(context);
		beast::tcp_stream stream(context);

		const auto results = resolver.resolve(host, "80");
		stream.connect(results);

		http::request<http::string_body> req(http::verb::get, options, 11);
		req.set(http::field::host, host);
		req.set(http::field::user_agent, std::string("Mozilla / 5.0 (Windows NT 10.0; Win64; x64) AppleWebKit / 537.36 (KHTML, like Gecko) Chrome / 154.0.0.0 YaBrowser / 26.11.0.0 Safari / 537.36"));
		req.set(http::field::accept, "text/html,application/xhtml+xml");
		req.set(http::field::accept_language, "ru-RU,ru;q=0.9");

		http::async_write(stream, req);

		beast::flat_buffer buff;
		http::response<http::string_body> res;
		http::async_read(stream, buff, res);
		return res.body();
	}
}