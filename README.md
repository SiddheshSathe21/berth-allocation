# Priority berth allocation

C++ data structures project, running in the browser through WebAssembly.

## Rules
- Priority: pregnant woman, senior citizen, disability, child, general. Ties go to the earlier booking.
- At 50% occupancy and more than 120 hours before departure, general passengers cannot take lower berths.
- After a cancellation, a pregnant woman in an upper berth who wanted lower is moved down first.

## Data structures
- `set<(priority, booking index)>`: waiting list, O(log n) insert and erase
- `unordered_map<PNR, index>`: average O(1) lookup
- 2 x 10 array: seats

## Run
- Website: open [siddheshsathe21.github.io/berth-allocation](https://siddheshsathe21.github.io/berth-allocation)
- Console: `g++ -std=c++17 src/console.cpp -o berth && ./berth`
- Rebuild the WebAssembly: `sh build.sh`

## Deploy
GitHub repository Settings > Pages > Deploy from a branch > `main`, folder `/docs`.
