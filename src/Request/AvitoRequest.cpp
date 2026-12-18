#include "AvitoRequest.hpp"

Req::ParseHtml::ParseHtml(const std::string& ua_path, const std::string& hf_path)
{
	if (ua_path.empty() || hf_path.empty()) {
		return;
	}
	FillAgents(ua_path);
	FillHttpFields(hf_path);
}

Req::ParseHtml::ParseHtml(const ParseHtml& right)
{
	if (&right == this) {
		return;
	}
	user_agents = right.user_agents;
	http_fields = right.http_fields;
}

Req::ParseHtml& Req::ParseHtml::operator=(const ParseHtml& right)
{
	ParseHtml cp{ right };
	swap(cp);
	return *this;
}

Req::ParseHtml::ParseHtml(ParseHtml&& right) noexcept
{
	if (this == &right) {
		return;
	}
	user_agents = std::move(right.user_agents);
	http_fields = std::move(right.http_fields);
}

Req::ParseHtml& Req::ParseHtml::operator=(ParseHtml&& right) noexcept
{
	ParseHtml cp(std::move(right));
	swap(right);
	return *this;
}

void Req::ParseHtml::swap(ParseHtml& copy) noexcept
{
	std::swap(user_agents, copy.user_agents);
	std::swap(http_fields, copy.http_fields);
}

void Req::ParseHtml::FillAgents(const std::string& path_file)
{
	std::ifstream file(path_file, std::ios::in);
	if (!file.is_open()) {
		return;
	}
	char buff[512];
	while (!file.eof()) {
		file.getline(buff, 512, '\n');
		user_agents.push_back(buff);
	}
	file.close();
}

void Req::ParseHtml::FillHttpFields(const std::string& path_file)
{
	std::ifstream file(path_file, std::ios::in);
	if (!file.is_open()) {
		return;
	}
	http_fields = nlohmann::json::parse(file);
}

http::request<http::empty_body> Req::ParseHtml::GetFields(const std::string& host, const std::string& options) const
{
	http::request<http::empty_body> req(http::verb::get, options, 11);
	for (auto& el : http_fields.items()) {
		req.set(el.key(), el.value());
	}
	req.set(http::field::host, host);
	req.set(http::field::user_agent, user_agents[RandomIntInRange(0, user_agents.size() - 1)]);
	return req;
}

int Req::ParseHtml::RandomIntInRange(int min, int max) const
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> distrib(min, max);
	return distrib(gen);
}

std::string Req::ParseHtml::MakeRequest(const std::string& host, const std::string& options) const
{
	net::io_context context;
	ssl::context ctx(ssl::context::tls_client);
	ssl::stream<tcp::socket> stream(context, ctx);
	tcp::resolver resolver(context);

	net::connect(stream.next_layer(), resolver.resolve(host, "443"));
	stream.handshake(ssl::stream_base::client);

	http::request<http::empty_body> req = GetFields(host, options);
	http::write(stream, req);

	beast::flat_buffer buff;
	http::response<http::dynamic_body> res;
	http::read(stream, buff, res);
	std::cout << res.result() << std::endl;
	return beast::buffers_to_string(res.body().data());
}