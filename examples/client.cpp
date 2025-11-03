#include "cchttp.hpp"
#include "request.hpp"
#include <iostream>

int main(int argc, char *argv[]) {
  auto r = cchttp::client::fetch(
      cchttp::network::packet::RequestMethod::kGet,
      "https://aider.meizu.com/app/weather/listWeather?cityIds=101240101");
  std::cout << r.ToString() << "\n";
  return 0;
}
