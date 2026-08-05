#include <iostream>
#include <string>
using namespace std;

class Lieutenant {
private:
    string name;
    int received;
    int votes[3];
    int voteCount;
    bool traitor;

public:
    void setLieutenant(string n, bool isTraitor) {
        name = n;
        traitor = isTraitor;
        voteCount = 0;
        received = -1;
    }

    string getName() {
        return name;
    }

    bool isTraitor() {
        return traitor;
    }

    void receiveFromCommander(int value) {
        received = value;
        votes[0] = value;
        voteCount = 1;
        cout << "  Commander -> " << name << ": " << value << endl;
    }

    int valueToSend() {
        if (traitor)
            return 1 - received;
        return received;
    }

    void receiveFromOther(int value) {
        votes[voteCount] = value;
        voteCount++;
    }

    int decide() {
        int ones = 0, zeros = 0;
        for (int i = 0; i < voteCount; i++) {
            if (votes[i] == 1)
                ones++;
            else
                zeros++;
        }
        return (ones >= zeros) ? 1 : 0;
    }

    void printDecision() {
        cout << "  " << name;
        if (traitor)
            cout << " (TRAITOR)";
        else
            cout << " (loyal)";
        cout << " votes=[";
        for (int i = 0; i < voteCount; i++) {
            cout << votes[i];
            if (i < voteCount - 1)
                cout << ", ";
        }
        cout << "] => " << decide() << endl;
    }
};

class ByzantineSim {
private:
    Lieutenant L[3];
    int commanderValue;

public:
    void setup(int order, int traitorIndex) {
        commanderValue = order;
        L[0].setLieutenant("L1", traitorIndex == 0);
        L[1].setLieutenant("L2", traitorIndex == 1);
        L[2].setLieutenant("L3", traitorIndex == 2);
    }

    void run() {
        cout << "Commander order: " << commanderValue
             << " (1=ATTACK, 0=RETREAT)" << endl;

        bool anyTraitor = false;
        for (int i = 0; i < 3; i++) {
            if (L[i].isTraitor()) {
                cout << "Traitor lieutenant: " << L[i].getName() << endl;
                anyTraitor = true;
            }
        }
        if (!anyTraitor)
            cout << "All lieutenants loyal" << endl;

        for (int i = 0; i < 3; i++)
            L[i].receiveFromCommander(commanderValue);

        for (int s = 0; s < 3; s++) {
            for (int d = 0; d < 3; d++) {
                if (s == d)
                    continue;
                int value = L[s].valueToSend();
                L[d].receiveFromOther(value);
                cout << "  " << L[s].getName() << " -> " << L[d].getName()
                     << ": " << value << endl;
            }
        }

        cout << "\nDecisions:" << endl;
        for (int i = 0; i < 3; i++)
            L[i].printDecision();
    }
};

int main() {
    ByzantineSim sim;

    cout << "=== Case 1: no traitor ===" << endl;
    sim.setup(1, -1);
    sim.run();

    cout << "\n=== Case 2: L2 is traitor ===" << endl;
    sim.setup(1, 1);
    sim.run();

    return 0;
}
