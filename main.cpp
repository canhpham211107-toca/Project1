
#include "eniesLobby.h"

using namespace std;

int main(int argc, const char * argv[]) {
    string inputFile = "D:\\Daihoc\\Code\\C++\\initial_v1.1\\sample_input";
    EniesLobbyBattle battle(inputFile);
    battle.runBattle();
    cout << battle.getResult() << endl;
    return 0;
}

