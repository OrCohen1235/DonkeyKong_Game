// DonkeyKongNew.cpp
#include "game.h"
#include "gameLoading.h"

// Global variable declarations

int main(int argc, char** argv)
{
    bool isLoad = argc > 1 && std::string(argv[1]) == "-load";
    bool isSilent = isLoad && argc > 2 && std::string(argv[2]) == "-silent";
    bool isSave = argc > 1 && std::string(argv[1]) == "-save";

    game* DonkeyKong = nullptr;

    if (isLoad) {
        DonkeyKong = new gameLoading(isSilent);
    }
    else {
        DonkeyKong = new game(isSave, isSilent);
    }

    if (DonkeyKong) {
        DonkeyKong->run();
        delete DonkeyKong;
    }

    return 0;
}


//#include <iostream>
//#include <fstream>
//
//void createBoardFile(const std::string& filename) {
//    const char* originalBoard[25] =
//    {
//        "                                                                                ", //0
//        "                                                                                ", //1	
//        "  L                              $       &      $                               ", //2
//        "                             ===============  =========                                    ", //3
//        "                                H                    H                          ", //4
//        "                                H     x          x    H                          ", //5
//        "                         <<<<<<<<<<<<<<<< >>>>>>>>>>>>>>>>                      ", //6
//        "                        &          H              H                             ", //7
//        "                                  H              H                             ", //8
//        "             <<============ ============>>>>>>>>>>>> <<<<============           ", //9
//        "            ===       H                  x                     H                 ", //10
//        "  x        ===   x      H                                        H                 ", //11
//        "          ===                                             =================       ", //12
//        "         =====                    H                                     H         ", //13
//        "                               H     @                               H         ", //14
//        "   >>>>>>>>>>>>>          ====================               <<<<<<<<<<<<<<<    ", //15
//        "     H                         p          H                     H               ", //16
//        "     H             x                      H           @         H               ", //17
//        " =======================    ======================   ===================        ", //18
//        "               H                             H          H             H         ", //19
//        "               H   x                         H          H             H         ", //20
//        "             >>>>>>>>>>>>>>>>>>>             H          H             H         ", //21
//        "           >><             H    ======       H          H             H         ", //22
//        "                x          H        @        H          H             H         ", //23
//        "================================================================================", //24
//    };
//
//    // Create and open the file for writing
//    std::ofstream file(filename);
//
//    // Check if the file was opened successfully
//    if (file.is_open()) {
//        for (int i = 0; i < 25; i++) {
//            file << originalBoard[i] << "\n"; // Write each row to the file with a newline
//        }
//
//        // Close the file
//        file.close();
//        std::cout << "File created successfully: " << filename << std::endl;
//    }
//    else {
//        std::cerr << "Unable to open the file: " << filename << std::endl;
//    }
//}
//
//int main() {
//    // Create a file named "gameBoard.txt"
//    createBoardFile("gameBoard.txt");
//    return 0;
//}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
