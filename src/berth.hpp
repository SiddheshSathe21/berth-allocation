// Allocation rules. Shared by the console app and the website.
#pragma once
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

const int COACHES = 2, SEATS = 10, LOWER = 5;

struct Passenger {
    int pnr, priority;          // priority 1 is highest
    std::string name;
    bool wantsLower, strict, active;
    int coach, seat;            // -1 while waiting
};

class BerthSystem {
public:
    std::vector<Passenger> passengers;            // in booking order
    std::unordered_map<int, int> byPnr;           // PNR -> index, O(1)
    std::set<std::pair<int, int>> waiting;        // (priority, index), O(log n)
    int seats[COACHES][SEATS];
    int hours = 720;

    BerthSystem() {
        for (auto &coach : seats)
            for (int &s : coach) s = -1;
    }

    int occupancy(int c) const {
        int n = 0;
        for (int s : seats[c]) n += s != -1;
        return n;
    }

    bool lowerProtected(int c) const { return occupancy(c) >= 5 && hours > 120; }

    int book(const std::string &name, int priority, bool wantsLower, bool strict) {
        if (name.empty() || priority < 1 || priority > 5) return -1;
        int i = passengers.size(), pnr = 1001 + i;
        passengers.push_back({pnr, priority, name, wantsLower, strict, true, -1, -1});
        byPnr[pnr] = i;
        if (!allocate(i)) waiting.insert({priority, i});
        return pnr;
    }

    bool cancel(int pnr) {
        auto it = byPnr.find(pnr);
        if (it == byPnr.end() || !passengers[it->second].active) return false;
        int i = it->second;
        Passenger &p = passengers[i];
        if (p.seat >= 0) seats[p.coach][p.seat] = -1;
        waiting.erase({p.priority, i});
        p.active = false;
        p.coach = p.seat = -1;
        medicalUpgrade();
        processWaiting();
        return true;
    }

    void setHours(int h) {
        hours = h < 0 ? 0 : h;
        processWaiting();
    }

private:
    int findSeat(int c, bool lower, int priority) const {
        if (lower && priority == 5 && lowerProtected(c)) return -1;
        int start = lower ? 0 : LOWER, end = lower ? LOWER : SEATS;
        for (int s = start; s < end; s++)
            if (seats[c][s] == -1) return s;
        return -1;
    }

    bool allocate(int i) {
        Passenger &p = passengers[i];
        for (int c = 0; c < COACHES; c++) {
            int s = findSeat(c, p.wantsLower, p.priority);
            if (s == -1 && !p.strict) s = findSeat(c, !p.wantsLower, p.priority);
            if (s != -1) {
                seats[c][s] = i;
                p.coach = c;
                p.seat = s;
                return true;
            }
        }
        return false;
    }

    // A pregnant woman in an upper berth moves down when a lower one frees up.
    void medicalUpgrade() {
        for (int c = 0; c < COACHES; c++) {
            int lower = findSeat(c, true, 1);
            if (lower == -1) continue;
            for (int i = 0; i < (int)passengers.size(); i++) {
                Passenger &p = passengers[i];
                if (p.active && p.priority == 1 && p.wantsLower && p.seat >= LOWER) {
                    seats[p.coach][p.seat] = -1;
                    seats[c][lower] = i;
                    p.coach = c;
                    p.seat = lower;
                    break;
                }
            }
        }
    }

    void processWaiting() {
        for (auto it = waiting.begin(); it != waiting.end();)
            if (allocate(it->second)) it = waiting.erase(it);
            else ++it;
    }
};
