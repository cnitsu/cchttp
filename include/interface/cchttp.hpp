#ifndef CCHTTP_HPP_
#define CCHTTP_HPP_

#include "request.hpp"
#include "response.hpp"
#include <string>
namespace cchttp {

namespace server {

void run(short port = 8080);

}

namespace client {

using cchttp::network::packet::HttpResponse;
using cchttp::network::packet::RequestMethod;
const HttpResponse fetch(RequestMethod method, const std::string &url);

} // namespace client

} // namespace cchttp

#endif // !CCHTTP_HPP_
