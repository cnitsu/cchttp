#include "cchttp.hpp"
#include "network.hpp"
#include "response.hpp"
#include "router.hpp"

using cchttp::route::handler;

int main(int argc, char *argv[]) {
  static handler hello_handler =
      [](const cchttp::network::Socket &client,
         const cchttp::network::packet::HttpRequest &) {
        std::unordered_map<std::string, std::string> headers;
        cchttp::network::packet::HttpResponse response(
            200, "OK", "<h1>Hello ccHttp</h1>", headers);
        client.Send(response.ToString());
      };

  cchttp::route::Router &router = cchttp::route::Router::GetInstance();
  router.Get("/hello", hello_handler);
  cchttp::server::run();
}
