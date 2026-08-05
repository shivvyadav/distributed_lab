#include <iostream>
#include <string>
using namespace std;

class Participant {
private:
    string name;
    bool canCommit;
    string state;

public:
    void setParticipant(string n, bool vote) {
        name = n;
        canCommit = vote;
        state = "INIT";
    }

    string getName() {
        return name;
    }

    string getState() {
        return state;
    }

    bool prepare() {
        if (canCommit) {
            state = "READY";
            cout << "  " << name << ": YES (READY)" << endl;
            return true;
        }
        state = "ABORT";
        cout << "  " << name << ": NO (ABORT)" << endl;
        return false;
    }

    void commit() {
        state = "COMMIT";
        cout << "  " << name << ": COMMIT" << endl;
    }

    void abort() {
        state = "ABORT";
        cout << "  " << name << ": ABORT" << endl;
    }
};

class Coordinator {
private:
    Participant *parts;
    int n;

public:
    Coordinator(Participant *p, int count) {
        parts = p;
        n = count;
    }

    void run() {
        cout << "Phase 1: PREPARE" << endl;
        bool allYes = true;

        for (int i = 0; i < n; i++) {
            if (!parts[i].prepare())
                allYes = false;
        }

        cout << "\nPhase 2: DECISION" << endl;
        if (allYes) {
            cout << "Coordinator decision: COMMIT" << endl;
            for (int i = 0; i < n; i++)
                parts[i].commit();
        } else {
            cout << "Coordinator decision: ABORT" << endl;
            for (int i = 0; i < n; i++)
                parts[i].abort();
        }

        cout << "\nFinal states:" << endl;
        for (int i = 0; i < n; i++)
            cout << "  " << parts[i].getName() << ": "
                 << parts[i].getState() << endl;
    }
};

int main() {
    cout << "=== Case 1: all vote YES ===" << endl;
    Participant a[3];
    a[0].setParticipant("BankA", true);
    a[1].setParticipant("BankB", true);
    a[2].setParticipant("BankC", true);
    Coordinator c1(a, 3);
    c1.run();

    cout << "\n=== Case 2: one votes NO ===" << endl;
    Participant b[3];
    b[0].setParticipant("BankA", true);
    b[1].setParticipant("BankB", false);
    b[2].setParticipant("BankC", true);
    Coordinator c2(b, 3);
    c2.run();

    return 0;
}
