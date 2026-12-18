#pragma once

#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <random>
#include <unordered_map>

#include <boost/beast/core.hpp>
#include <boost/beast/http.hpp>
#include <boost/beast/version.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>
#include <boost/asio/ssl.hpp>
#include <nlohmann/json.hpp>

namespace beast = boost::beast;
namespace http = beast::http;
namespace ssl = boost::asio::ssl;
namespace net = boost::asio;
using tcp = net::ip::tcp;

namespace Req {
	std::string GetUserAgent(const std::string& path_file);

	std::string make_req(const std::string& host, const std::string& options) {
		net::io_context context;
		ssl::context ctx(ssl::context::tls_client);
		ssl::stream<tcp::socket> stream(context, ctx);
		tcp::resolver resolver(context);

		net::connect(stream.next_layer(), resolver.resolve(host, "443"));
		stream.handshake(ssl::stream_base::client);

		http::request<http::empty_body> req(http::verb::get, options, 11);
		req.set(http::field::host, host);
		req.set(http::field::user_agent, GetUserAgent("C:\\Users\\lisen\\OneDrive\\Рабочий стол\\avito-pars-aiogram\\user_agent_pc.txt"));
		req.set(http::field::accept_language, "end-use=0.9");
		req.set(http::field::cookie, "{'srv_id': 'G8CKFP_Ats-HPpvi.sFfTCj8ZPQl9JIuKWeFHCqWFpzTY3A4Btf3SnsLItB4rkKfa7EBtOaVp7zTl5aQ=.slUOeVX5EzcmFiL-nb1IeAmU6m4GPuL1xRpr9GiidoY=.web', 'u': '32q5yws5.qdxrez.zw2hsnytb8g0', 'v': '1730148245', 'luri': 'all', 'buyer_location_id': '621540', 'sx': 'H4sIAAAAAAAC%2FwTAUQ6DIAwG4Lv8z3vQlurkNq3YZSRLdMkIjHB3vw6VZL7s9AxqSior7TJtiXlzIUszYkdBxF8uP%2B17fCg0sVryWdu7%2FLL69cq14YEDcV55Ig6L8Bh3AAAA%2F%2F820YglWwAAAA%3D%3D', 'dfp_group': '15'}");
		req.set(http::field::accept_encoding, "gzip, deflate, br");
		req.set(http::field::connection, "keep-alive");
		req.set(http::field::referer, "https://www.avito.ru/");

		http::write(stream, req);

		beast::flat_buffer buff;
		http::response<http::dynamic_body> res;
		http::read(stream, buff, res);
		std::cout << res.result() << std::endl;
		return beast::buffers_to_string(res.body().data());
	}

	class ParseHtml {
		std::vector<std::string> user_agents;
		nlohmann::json http_fields;
	public:
		ParseHtml() = delete;
		ParseHtml(const std::string&, const std::string&);
		ParseHtml(const ParseHtml&);
		ParseHtml& operator=(const ParseHtml&);
		ParseHtml(ParseHtml&&) noexcept;
		ParseHtml& operator=(ParseHtml&&)noexcept;
		~ParseHtml() = default;
	private:
		void swap(ParseHtml&) noexcept;
		void FillAgents(const std::string& path_file);
		void FillHttpFields(const std::string& path_file);
		//void WriteHttpFields(const std::string& path_file);
		http::request<http::empty_body> GetFields(const std::string& host, const std::string& options) const;
		int RandomIntInRange(int min, int max) const;
	public:
		std::string MakeRequest(const std::string& host, const std::string& options) const;
	};
}