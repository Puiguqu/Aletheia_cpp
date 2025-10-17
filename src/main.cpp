#include "aletheia/runtime.hpp"
#include "aletheia/logger.hpp"
#include <string>
#include <vector>
#include <iostream>

using namespace aletheia;

static void usage(){
    std::cout <<
    "Aletheia CLI\n"
    "  run --plan <text>        Execute planning pipeline\n"
    "  list-plugins             Show loaded plugins\n"
    "  help\n";
}

int main(int argc, char** argv){
    Runtime rt;
    if(!init_runtime(rt, "config.json")) {
        log_err("failed to init runtime");
        return 1;
    }
    load_plugins(rt);

    std::vector<std::string> args(argv+1, argv+argc);
    if (args.empty() || args[0] == "help") {
        usage(); return 0;
    }

    if (args[0] == "list-plugins") {
        for (auto& p : rt.plugins) std::cout << p->name() << "\n";
        return 0;
    }

    if (args[0] == "run") {
        std::string plan_text;
        for (size_t i=1;i<args.size();++i){
            if (args[i] == "--plan" && i+1<args.size()){ plan_text = args[i+1]; ++i; }
        }
        if (plan_text.empty()){ std::cerr << "missing --plan <text>\n"; return 2; }
        if (rt.plugins.empty()){ std::cerr << "no plugins loaded\n"; return 3; }

        // for now: pass through first plugin
        auto& p = rt.plugins.front();
        auto out = p->plan(rt, plan_text);
        std::cout << out << "\n";
        return 0;
    }

    usage();
    return 0;
}
