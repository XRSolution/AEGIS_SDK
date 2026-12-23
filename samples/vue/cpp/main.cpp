// main.cpp - entry point. Paths are UTF-8, so Windows arguments are converted first.
#include "samples.h"
#include <cstdio>
#include <string>
#include <vector>
#if defined(_WIN32)
#  ifndef NOMINMAX
#    define NOMINMAX
#  endif
#  include <windows.h>
#endif

static int run(const std::vector<std::string>& args)
{
    const std::string command = args.size() > 1 ? args[1] : "";
    try {
        if (command == "info"   && args.size() == 3) { info(args[2]); return 0; }
        if (command == "solids" && args.size() == 3) { solids(args[2]); return 0; }
        if (command == "tree"   && args.size() == 3) { tree(args[2]); return 0; }
        if (command == "obj"    && args.size() == 4) { exportObj(args[2], args[3]); return 0; }
        if (command == "async"  && args.size() == 3) { openAsync(args[2]); return 0; }
    } catch (const vuesdk::Error& e) {              // every SDK failure arrives here
        std::fprintf(stderr, "vuesdk error %d: %s\n", (int)e.status(), e.what());
        return 1;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
    std::puts("usage:\n"
              "  vuesample info   <model.vue>\n"
              "  vuesample solids <model.vue>\n"
              "  vuesample tree   <model.vue>\n"
              "  vuesample obj    <model.vue> <output.obj>\n"
              "  vuesample async  <model.vue>");
    return 2;
}

#if defined(_WIN32)
static std::string toUtf8(const wchar_t* w)
{
    const int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
    std::string s(n > 0 ? n - 1 : 0, '\0');
    if (n > 1) WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, nullptr, nullptr);
    return s;
}
int wmain(int argc, wchar_t** argv)
{
    SetConsoleOutputCP(CP_UTF8);
    std::vector<std::string> args;
    for (int i = 0; i < argc; ++i) args.push_back(toUtf8(argv[i]));
    return run(args);
}
#else
int main(int argc, char** argv) { return run(std::vector<std::string>(argv, argv + argc)); }
#endif
