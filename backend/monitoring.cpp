
#include "monitoring.h"

int main() {
    PCMonitoring pcmonitrng;
    return pcmonitrng.run();
}


int PCMonitoring::run() {
    sg_init(1);
   // sg_drop_privileges();
    sg_get_cpu_percents(NULL);

    crow::SimpleApp app;

    static std::unordered_set<crow::websocket::connection*> users;
    static std::mutex mtx;

    auto& ws_route = CROW_ROUTE(app, "/ws").websocket(&app);
    
    ws_route.onopen([&](crow::websocket::connection& conn) {
        std::cout << "success connection to WebSocket\n";
        std::lock_guard<std::mutex> _(mtx);
        users.insert(&conn);
    });

    ws_route.onclose([&](crow::websocket::connection& conn, const std::string& reason, uint16_t status) {
        std::cout << "client offline. status: " << status << "\n";
        std::lock_guard<std::mutex> _(mtx);
        users.erase(&conn);
    });

    ws_route.onmessage([](crow::websocket::connection&, const std::string&, bool) {});

    CROW_ROUTE(app, "/")
    ([]() {
        std::ifstream file("./frontend/index.html", std::ios::binary);
        if (!file.is_open()) return crow::response(404, "index.html missing");
        std::stringstream buffer;
        buffer << file.rdbuf();
        crow::response res(buffer.str());
        res.set_header("Content-Type", "text/html");
        return res;
    });

    CROW_ROUTE(app, "/<path>")
    ([](const std::string& path) {

        if (path == "ws") return crow::response(404, "Not a file");

        std::string file_path = "./frontend/" + path;
        std::ifstream file(file_path, std::ios::binary);
        
        if (!file.is_open()) {
            return crow::response(404, "File Not Found");
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        crow::response res(buffer.str());
        
        if (path.size() >= 4 && path.substr(path.size() - 4) == ".css") {
            res.set_header("Content-Type", "text/css");
        } else if (path.size() >= 3 && path.substr(path.size() - 3) == ".js") {
            res.set_header("Content-Type", "application/javascript");
        } else {
            res.set_header("Content-Type", "text/html");
        }
        return res;
    });

    std::thread global_broadcast_thread([this]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        while (true) {
            std::string current_metrics = this->collect_data();
            {
                std::lock_guard<std::mutex> _(mtx);
                for (auto* user : users) user->send_text(current_metrics);
            }
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
    });
    global_broadcast_thread.detach();
    std::cout<<"server running on http://127.0.0.1:8080\n";
    //std::system("xdg-open http://127.0.0.1:8080 2</dev/null");//i will never do it again

    app.port(8080).bindaddr("0.0.0.0").multithreaded().run();

    return 0;
}

std::string PCMonitoring::collect_data() {
    nlohmann::json json_data;
    sg_cpu_percents *cpu_data = sg_get_cpu_percents(NULL);
    if (cpu_data != NULL) {
        json_data["cpu"]["user"] = cpu_data->user;
        json_data["cpu"]["kernel"] = cpu_data->kernel ;
        json_data["cpu"]["idle"] = cpu_data->idle;
    }

    sg_mem_stats *mem_data = sg_get_mem_stats(NULL);
    if (mem_data != NULL) {
        uint64_t to_mb = 1024 * 1024;
        json_data["ram"]["total"] = mem_data->total / to_mb;
        json_data["ram"]["used"]  = mem_data->used / to_mb;
        json_data["ram"]["free"]  = mem_data->free / to_mb;
        json_data["ram"]["cache"] = mem_data->cache / to_mb;
        json_data["ram"]["systime"] = mem_data->systime;
    }
    this->data = json_data.dump();
    return json_data.dump();
}
