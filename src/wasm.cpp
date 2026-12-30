// Functions the web page can call.
#include <cstdio>
#include "berth.hpp"
#define EXPORT(n) extern "C" __attribute__((export_name(#n)))

static BerthSystem sys;
static char input[256];
static std::string out;

EXPORT(input_buffer) char *input_buffer() { return input; }
EXPORT(book) int book(int priority, int lower, int strict) {
    return sys.book(input, priority, lower, strict);
}
EXPORT(cancel) int cancel(int pnr) { return sys.cancel(pnr); }
EXPORT(set_hours) void set_hours(int h) { sys.setHours(h); }

static std::string quote(const std::string &s) {
    std::string r = "\"";
    for (unsigned char c : s) {
        if (c < 32) continue;
        if (c == '"' || c == '\\') r += '\\';
        r += c;
    }
    return r + "\"";
}

EXPORT(state) const char *state() {
    out = "{\"hours\":" + std::to_string(sys.hours) + ",\"protected\":[";
    for (int c = 0; c < COACHES; c++)
        out += std::string(c ? "," : "") + (sys.lowerProtected(c) ? "true" : "false");
    out += "],\"passengers\":[";
    // Booked passengers first, then the waiting list in priority order.
    bool first = true;
    auto add = [&](const Passenger &p) {
        char b[96];
        snprintf(b, sizeof b, "%s{\"pnr\":%d,\"priority\":%d,\"coach\":%d,\"seat\":%d,\"name\":",
                 first ? "" : ",", p.pnr, p.priority, p.coach, p.seat);
        out += b + quote(p.name) + "}";
        first = false;
    };
    for (auto &p : sys.passengers)
        if (p.active && p.seat >= 0) add(p);
    for (auto &w : sys.waiting) add(sys.passengers[w.second]);
    out += "]}";
    return out.c_str();
}
