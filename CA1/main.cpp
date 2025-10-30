#include "global.hpp"
#include "io.hpp"

int main() {
    try {
        Interface interface;
        interface.run();
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return EXIT_FAILURE;
    }
    catch (...) {
        cerr << "Unknown error occurred" << endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}