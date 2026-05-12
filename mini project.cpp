#include <iostream>
#include <iomanip>
using namespace std;

// ================= PLAYER CLASS =================
class Player {
public:
    string name;

    // Batting stats
    int runs, balls, fours, sixes;

    // Bowling stats
    int ballsBowled, runsGiven, wickets;

    Player() {
        runs = balls = fours = sixes = 0;
        ballsBowled = runsGiven = wickets = 0;
    }

    // Strike Rate
    float strikeRate() {
        if (balls == 0) return 0;
        return (runs * 100.0) / balls;
    }

    // Economy Rate
    float economy() {
        if (ballsBowled == 0) return 0;
        float overs = ballsBowled / 6.0;
        return runsGiven / overs;
    }
};

// ================= TEAM CLASS =================
class Team {
public:
    string name;
    Player players[11];

    int totalRuns;
    int wickets;
    int balls;  // total balls played

    Team() {
        totalRuns = wickets = balls = 0;
    }

    void inputTeam() {
        cout << "Enter Team Name: ";
        cin >> name;

        cout << "Enter 11 Players:\n";
        for (int i = 0; i < 11; i++) {
            cout << "Player " << i + 1 << ": ";
            cin >> players[i].name;
        }
    }

    float overs() {
        return balls / 6 + (balls % 6) * 0.1;
    }

    float runRate() {
        if (balls == 0) return 0;
        return (totalRuns * 6.0) / balls;
    }
};

// ================= MATCH CLASS =================
class Match {
private:
    Team team1, team2;
    Team *batting, *bowling;
    int striker, nonStriker, nextBatsman;

public:
    void startMatch() {
        cout << "===== CRICKET MATCH START =====\n\n";

        // Input both teams
        team1.inputTeam();
        cout << endl;
        team2.inputTeam();

        toss();

        playInnings();

        // Swap teams for second innings
        swap(batting, bowling);

        cout << "\n--- SECOND INNINGS ---\n";
        resetBatting();
        playInnings();

        result();
    }

    // Toss function
    void toss() {
        int choice;
        cout << "\nToss Time!\n";
        cout << "1. " << team1.name << "\n2. " << team2.name << endl;
        cout << "Who won the toss? ";
        cin >> choice;

        int opt;
        cout << "Choose:\n1. Bat\n2. Bowl\n";
        cin >> opt;

        if (choice == 1 && opt == 1 || choice == 2 && opt == 2) {
            batting = (choice == 1) ? &team1 : &team2;
            bowling = (choice == 1) ? &team2 : &team1;
        } else {
            batting = (choice == 1) ? &team2 : &team1;
            bowling = (choice == 1) ? &team1 : &team2;
        }

        cout << batting->name << " will bat first.\n";
        resetBatting();
    }

    void resetBatting() {
        striker = 0;
        nonStriker = 1;
        nextBatsman = 2;
    }

    // Main game logic
    void playInnings() {
        int choice;

        while (batting->wickets < 10 && batting->balls < 120) {
            cout << "\n1.Run  2.Four  3.Six  4.Wicket  5.Wide  6.No Ball\n";
            cout << "Enter: ";
            cin >> choice;

            switch (choice) {
            case 1: {
                int run;
                cout << "Runs: ";
                cin >> run;

                batting->totalRuns += run;
                batting->players[striker].runs += run;
                batting->players[striker].balls++;

                batting->balls++;

                if (run % 2 != 0)
                    swap(striker, nonStriker);
                break;
            }

            case 2: // Four
                batting->totalRuns += 4;
                batting->players[striker].runs += 4;
                batting->players[striker].fours++;
                batting->players[striker].balls++;
                batting->balls++;
                break;

            case 3: // Six
                batting->totalRuns += 6;
                batting->players[striker].runs += 6;
                batting->players[striker].sixes++;
                batting->players[striker].balls++;
                batting->balls++;
                break;

            case 4: // Wicket
                batting->wickets++;
                batting->players[striker].balls++;
                batting->balls++;

                cout << batting->players[striker].name << " OUT!\n";

                striker = nextBatsman++;
                break;

            case 5: // Wide
                batting->totalRuns++;
                break;

            case 6: // No Ball
                batting->totalRuns++;
                break;
            }

            displayScore();

            // Stop if target achieved in 2nd innings
            if (batting == &team2 && batting->totalRuns > team1.totalRuns)
                break;
        }
    }

    // Display scoreboard
    void displayScore() {
        cout << "\n============================\n";
        cout << batting->name << " : "
             << batting->totalRuns << "/" << batting->wickets << endl;

        cout << "Overs: " << batting->overs()
             << "   Run Rate: " << fixed << setprecision(2)
             << batting->runRate() << endl;

        cout << "\nBatsmen:\n";
        cout << setw(15) << "Name"
             << setw(10) << "Runs"
             << setw(10) << "Balls"
             << setw(10) << "SR" << endl;

        for (int i = 0; i < batting->wickets + 2 && i < 11; i++) {
            cout << setw(15) << batting->players[i].name
                 << setw(10) << batting->players[i].runs
                 << setw(10) << batting->players[i].balls
                 << setw(10) << fixed << setprecision(2)
                 << batting->players[i].strikeRate() << endl;
        }

        cout << "============================\n";
    }

    // Result calculation
    void result() {
        cout << "\n===== MATCH RESULT =====\n";

        if (team1.totalRuns > team2.totalRuns) {
            cout << team1.name << " won by "
                 << (team1.totalRuns - team2.totalRuns) << " runs\n";
        } else if (team2.totalRuns > team1.totalRuns) {
            cout << team2.name << " won by "
                 << (10 - team2.wickets) << " wickets\n";
        } else {
            cout << "Match Draw!\n";
        }
    }
};

// ================= MAIN FUNCTION =================
int main() {
    Match m;
    m.startMatch();
    return 0;
}
