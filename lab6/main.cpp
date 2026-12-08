#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

#include "exercise1/check/CheckSuite.h"
#include "exercise1/check/HttpStatusCheck.h"
#include "exercise1/config/ConfigEntry.h"
#include "exercise1/sink/ConsoleSink.h"
#include "exercise1/sink/MemorySink.h"

int main() {
    std::cout << "1. HTTP checks\n";
    const ConfigEntry<std::string, int> expectedStatus("http.expectedStatus", 200);
    MemorySink memory;
    HttpStatusCheck health("/health", expectedStatus.getValue(), 200, 12.5, memory);
    HttpStatusCheck users("/users", expectedStatus.getValue(), 503, 40.0, memory);
    HttpStatusCheck version("/version", expectedStatus.getValue(), 200, 22.5, memory);

    CheckSuite suite;
    suite.add(health);
    Check *remaining[] = {&users, &version};
    suite.add(remaining, 2);
    Check &first = suite.at(0);
    std::cout << "First check: " << first.getName() << '\n';
    const CheckSuite &view = suite;

    Counter passed = suite.run();
    const CSamples<double, 8> &durations = view.getDurations();

    for (const std::string &message: memory.getMessages()) {
        std::cout << message << '\n';
    }
    std::cout << "Passed: " << passed << '/' << suite.getCount() << '\n';
    std::cout << std::fixed << std::setprecision(1)
            << "Latency ms: min=" << durations.min()
            << ", max=" << durations.max() << ", avg=" << durations.average() << '\n';

    std::cout << "\n2. Reusing checks\n";
    Counter repeated = suite.run();
    std::cout << "Second run: " << repeated << '/' << view.getCount()
            << ", samples=" << durations.getCount()
            << ", log messages=" << memory.getMessages().size() << '\n';
    CheckSuite smokeSuite;
    smokeSuite.add(health);
    Counter smokePassed = smokeSuite.run();
    std::cout << "Smoke suite: " << smokePassed << '/' << smokeSuite.getCount() << '\n';
    std::cout << "Combined passed: " << passed + smokePassed << '\n';

    ConsoleSink console;
    HttpStatusCheck consoleHealth("/health", expectedStatus.getValue(), 200, 12.5, console);
    consoleHealth.run();

    std::cout << "\n3. Counter operators\n";
    Counter counter(2);
    Counter old = counter++;
    std::cout << "counter++: old=" << old << ", current=" << counter << '\n';
    ++counter;
    std::cout << "++counter: current=" << counter << '\n';
    std::cout << "4 + 2 = " << counter + old << ", 4 - 2 = " << counter - old << '\n';
    Counter copied;
    copied = old = counter;
    std::cout << "copied = old = counter: " << copied << ", " << old << ", " << counter << '\n';

    std::cout << "\n4. Integer statistics\n";
    CSamples<int, 2> requests;
    requests.add(120);
    requests.add(81);
    std::cout << "Requests {120, 81}: min=" << requests.min()
            << ", max=" << requests.max() << ", avg=" << requests.average() << '\n';
    try {
        requests.add(999);
    } catch (const std::overflow_error &error) {
        std::cout << "Adding a third sample: " << error.what() << '\n';
    }
    requests.clear();
    std::cout << "After clear: samples=" << requests.getCount() << '\n';
    try {
        requests.average();
    } catch (const std::logic_error &error) {
        std::cout << "Average of empty samples: " << error.what() << '\n';
    }
    requests.add(42);
    std::cout << "Reused samples {42}: avg=" << requests.average() << '\n';

    std::cout << "\n5. Invalid index\n";
    try {
        suite.at(99);
    } catch (const std::out_of_range &error) {
        std::cout << "Accessing check 99: " << error.what() << '\n';
    }
}
