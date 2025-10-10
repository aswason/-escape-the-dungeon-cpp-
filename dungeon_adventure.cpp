
#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int main() {
    while (true) {
        cout << "==============================\n";
        cout << " ESCAPE THE DUNGEON (Simple) \n";
        cout << "==============================\n";
        cout << "You wake up in a dark, damp cell. Find a way out.\n\n";

        bool heardFootsteps = false;
        bool flickeringTorch = true;   // used later in a simple OR example
        bool haveKey = false;
        bool haveDagger = false;

        char approach; // s = sneak, r = rush
        cout << "Do you (s)neak or (r)ush down the corridor? ";
        cin >> approach;
        approach = tolower(approach);
        while (approach != 's' && approach != 'r') {
            cout << "Please type 's' to sneak or 'r' to rush: ";
            cin >> approach;
            approach = tolower(approach);
        }

        if (approach == 's') {
            cout << "You move quietly and notice a suspicious floor tile.\n";
            char stepOver; // y/n
            cout << "Step over it? (y/n): ";
            cin >> stepOver;
            stepOver = tolower(stepOver);

            if (stepOver == 'y') {
                cout << "No click. You pass safely.\n";
            } else {
                cout << "Click! Darts fire—you’re grazed. You made some noise.\n";
                heardFootsteps = true;
            }
        } else { // rush
            cout << "You sprint loudly. Your steps echo through the hall.\n";
            heardFootsteps = true;
        }

        // ---- Decision 2: fork (nested if/else) ----
        char forkChoice; // l = left, r = right
        cout << "\nThe path forks: (l)eft to an armory or (r)ight to a stairwell: ";
        cin >> forkChoice;
        forkChoice = tolower(forkChoice);
        while (forkChoice != 'l' && forkChoice != 'r') {
            cout << "Please type 'l' for left or 'r' for right: ";
            cin >> forkChoice;
            forkChoice = tolower(forkChoice);
        }

        if (forkChoice == 'l') {
            cout << "You find a dusty chest and a weapon rack.\n";
            char tryChest; // y/n
            cout << "Try the chest? (y/n): ";
            cin >> tryChest;
            tryChest = tolower(tryChest);

            if (tryChest == 'y') {
                if (flickeringTorch || !heardFootsteps) {
                    cout << "The lid lifts. You find a small KEY.\n";
                    haveKey = true;
                } else {
                    cout << "It won’t budge—maybe you were too noisy earlier.\n";
                }
            }

            char takeDagger; // y/n
            cout << "Take a dagger from the rack? (y/n): ";
            cin >> takeDagger;
            takeDagger = tolower(takeDagger);
            if (takeDagger == 'y') {
                haveDagger = true;
                cout << "You pocket a dagger.\n";
            }
        } else { // right
            cout << "You head toward the stairwell. Voices echo below—guards nearby.\n";
            if (heardFootsteps && !haveDagger) {
                cout << "This might be risky without a weapon.\n";
            }
        }

        cout << "\nYou enter a chamber with 3 doors labeled 1, 2, and 3.\n";
        cout << "A plaque reads: \"Only the observant find freedom.\"\n";

        int door;
        cout << "Choose a door (1-3): ";
        cin >> door;
        while (cin.fail() || door < 1 || door > 3) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Enter a valid number (1-3): ";
            cin >> door;
        }

        bool escaped = false;

        switch (door) {
            case 1: {
                cout << "Door 1 opens to a barred gate.\n";
                if (haveKey && (approach == 's' || !heardFootsteps)) {
                    cout << "Your key fits! The gate rises and moonlight shines in.\n";
                    escaped = true;
                } else {
                    cout << "Locked. Boots approach… ";
                    if (haveDagger) cout << "You fend off a guard but can’t escape.\n";
                    else cout << "You’re captured.\n";
                }
                break;
            }
            case 2: {
                cout << "Door 2 reveals three tiles: WIND, EMBER, STONE.\n";
                cout << "Type w = WIND, e = EMBER, s = STONE: ";
                char tile;
                cin >> tile;
                tile = tolower(tile);
                while (tile != 'w' && tile != 'e' && tile != 's') {
                    cout << "Please enter w/e/s: ";
                    cin >> tile;
                    tile = tolower(tile);
                }

                if (tile == 'w') {
                    cout << "A draft reveals a hidden grate. You slip through to freedom.\n";
                    escaped = true;
                } else if (tile == 'e') {
                    cout << "Heat flares—traps trigger. You retreat and are caught.\n";
                } else { // stone
                    if (haveDagger && !heardFootsteps) {
                        cout << "The stone sinks; a secret tunnel opens. You escape!\n";
                        escaped = true;
                    } else {
                        cout << "The mechanism jams. Guards arrive. Game over.\n";
                    }
                }
                break;
            }
            case 3: {
                cout << "Door 3: the warden’s study… and he’s here.\n";
                if (haveDagger && approach == 's') {
                    cout << "You disarm him quietly and climb out the window to freedom.\n";
                    escaped = true;
                } else {
                    cout << "He sounds the alarm. There’s no way out.\n";
                }
                break;
            }
        }

        if (escaped) cout << "\nYOU ESCAPED! 🎉\n";
        else          cout << "\nGAME OVER.\n";

        // Play again?
        cout << "\nPlay again? (y/n): ";
        char again;
        cin >> again;
        if (tolower(again) != 'y') {
            cout << "Thanks for playing!\n";
            break;
        }

        cout << "\n\n";
    }

    return 0;
}
