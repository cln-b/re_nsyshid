#include "webui.h"
#include "utils/FSUtils.hpp"

static std::string readAsset(const std::string &name) {
    const std::string path = "/vol/external01/wiiu/re_nsyshid/web/" + name + ".gz";
    std::string data(1024 * 1024, '\0');
    int size = FSUtils::ReadFromFile(path.c_str(), data.data(), data.size());
    data.resize(size > 0 ? size : 0);
    return data;
}

static HttpResponse serveAsset(const std::string &name, const std::string &type) {
    std::string data = readAsset(name);
    if (data.empty()) {
        return HttpResponse{404, "text/plain", "404 not found"};
    }
    HttpResponse res{200, type, data};
    res["Content-Encoding"] = "gzip";
    return res;
}

void registerWebUi(HttpServer &server) {
    auto index = [](const HttpRequest &) { return serveAsset("index.html", "text/html"); };

    server.when("/")->requested([](const HttpRequest &) {
        if (readAsset("index.html").empty()) {
            return HttpResponse{200, "text/plain", "re_nsyshid"};
        }
        return serveAsset("index.html", "text/html");
    });
    server.when("/dashboard")->requested(index);
    server.when("/docs")->requested(index);
    server.when("/swagger.json")->requested([](const HttpRequest &) { return serveAsset("swagger.json", "application/json"); });
    server.when("/vite.svg")->requested([](const HttpRequest &) { return serveAsset("vite.svg", "image/svg+xml"); });
    server.whenMatching("/assets/[A-Za-z0-9_.-]+")->requested([](const HttpRequest &req) {
        const std::string path = req.getPath();
        return serveAsset(path.substr(1), path.ends_with(".css") ? "text/css" : "application/javascript");
    });
}
