#include <iostream>
using namespace std;

const int N = 5;

class Process {
private:
    int id;
    bool alive;
    int coordinator;

public:
    void setProcess(int pid) {
        id = pid;
        alive = true;
        coordinator = N;
    }

    bool isAlive() {
        return alive;
    }

    void crash() {
        alive = false;
    }

    int getCoordinator() {
        return coordinator;
    }

    void setCoordinator(int c) {
        coordinator = c;
    }
};

Process processes[N + 1];

void announceCoordinator(int id) {
    cout << "P" << id << " becomes COORDINATOR" << endl;
    for (int i = 1; i <= N; i++) {
        if (processes[i].isAlive()) {
            processes[i].setCoordinator(id);
            cout << "  P" << id << " -> COORDINATOR to P" << i << endl;
        }
    }
}

void startElection(int id) {
    cout << "P" << id << " starts election" << endl;
    bool answered = false;

    for (int i = id + 1; i <= N; i++) {
        if (processes[i].isAlive()) {
            cout << "  P" << id << " -> ELECTION to P" << i << endl;
            cout << "  P" << i << " -> OK to P" << id << endl;
            answered = true;
            startElection(i);
            return;
        }
        cout << "  P" << id << " -> ELECTION to P" << i << " (no reply)" << endl;
    }

    if (!answered)
        announceCoordinator(id);
}

int main() {
    for (int i = 1; i <= N; i++)
        processes[i].setProcess(i);

    cout << "Initial coordinator: P" << N << endl;

    cout << "\nP5 crashes" << endl;
    processes[5].crash();

    cout << "\nP2 starts election" << endl;
    startElection(2);

    cout << "\nFinal result:" << endl;
    for (int i = 1; i <= N; i++) {
        if (processes[i].isAlive())
            cout << "  P" << i << " coordinator = P"
                 << processes[i].getCoordinator() << endl;
    }

    return 0;
}
