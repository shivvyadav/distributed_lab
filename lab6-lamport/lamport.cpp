#include <iostream>
#include <string>
using namespace std;

class Process {
private:
    string name;
    int clock;

public:
    Process(string n) {
        name = n;
        clock = 0;
    }

    string getName() {
        return name;
    }

    int getClock() {
        return clock;
    }

    void internalEvent(string label) {
        clock = clock + 1;
        cout << "[" << clock << "] " << name << ": internal " << label << endl;
    }

    void sendEvent(Process &receiver, string msg) {
        clock = clock + 1;
        cout << "[" << clock << "] " << name << ": send " << msg
             << " to " << receiver.getName() << endl;
        receiver.receiveEvent(name, msg, clock);
    }

    void receiveEvent(string sender, string msg, int msgClock) {
        if (msgClock > clock)
            clock = msgClock;
        clock = clock + 1;
        cout << "[" << clock << "] " << name << ": receive " << msg
             << " from " << sender << endl;
    }
};

int main() {
    Process p1("P1");
    Process p2("P2");
    Process p3("P3");

    p1.internalEvent("A");
    p1.sendEvent(p2, "m1");
    p2.internalEvent("B");
    p2.sendEvent(p3, "m2");
    p3.internalEvent("C");
    p3.sendEvent(p1, "m3");
    p1.internalEvent("D");

    cout << "Final clock P1 = " << p1.getClock() << endl;
    cout << "Final clock P2 = " << p2.getClock() << endl;
    cout << "Final clock P3 = " << p3.getClock() << endl;

    return 0;
}
