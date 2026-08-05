#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
using namespace std;

class HDFS {
private:
    string files[20];
    string data[20];
    int fileCount;

public:
    HDFS() {
        fileCount = 0;
    }

    void status() {
        cout << "NameNode status: active" << endl;
        cout << "DataNode status: connected" << endl;
        cout << "Files stored: " << fileCount << endl;
    }

    void createDirectory(string path) {
        cout << "HDFS directory created: " << path << endl;
    }

    bool put(string localFile, string hdfsFile) {
        ifstream input(localFile);
        if (!input) {
            cout << "Unable to open local file: " << localFile << endl;
            return false;
        }

        stringstream buffer;
        buffer << input.rdbuf();
        files[fileCount] = hdfsFile;
        data[fileCount] = buffer.str();
        fileCount++;

        cout << "Uploaded: " << localFile << " -> " << hdfsFile << endl;
        return true;
    }

    void list(string path) {
        cout << "Files in " << path << ":" << endl;
        if (fileCount == 0) {
            cout << "  Directory is empty" << endl;
            return;
        }

        for (int i = 0; i < fileCount; i++)
            cout << "  " << files[i] << endl;
    }

    void read(string hdfsFile) {
        for (int i = 0; i < fileCount; i++) {
            if (files[i] == hdfsFile) {
                cout << data[i] << endl;
                return;
            }
        }
        cout << "File not found: " << hdfsFile << endl;
    }

    bool get(string hdfsFile, string localFile) {
        for (int i = 0; i < fileCount; i++) {
            if (files[i] == hdfsFile) {
                ofstream output(localFile);
                output << data[i];
                cout << "Downloaded: " << hdfsFile << " -> " << localFile << endl;
                return true;
            }
        }
        cout << "File not found: " << hdfsFile << endl;
        return false;
    }

    void remove(string hdfsFile) {
        for (int i = 0; i < fileCount; i++) {
            if (files[i] == hdfsFile) {
                for (int j = i; j < fileCount - 1; j++) {
                    files[j] = files[j + 1];
                    data[j] = data[j + 1];
                }
                fileCount--;
                cout << "Deleted from HDFS: " << hdfsFile << endl;
                return;
            }
        }
        cout << "File not found: " << hdfsFile << endl;
    }
};

void pauseDemo() {
    cout << "\nPress Enter to continue...";
    string input;
    getline(cin, input);
}

int main() {
    HDFS hdfs;
    string directory;
    string localFile;
    string content;
    string downloadFile;

    cout << "================================" << endl;
    cout << " Lab 5: HDFS File Operations" << endl;
    cout << "================================" << endl;

    cout << "\nHDFS cluster started." << endl;
    hdfs.status();

    pauseDemo();

    cout << "\nEnter an HDFS directory path [/ds_lab]: ";
    getline(cin, directory);
    if (directory.empty())
        directory = "/ds_lab";
    if (directory[0] != '/')
        directory = "/" + directory;
    hdfs.createDirectory(directory);

    pauseDemo();

    cout << "\nEnter a local filename [sample.txt]: ";
    getline(cin, localFile);
    if (localFile.empty())
        localFile = "sample.txt";

    cout << "Enter content for the file: ";
    getline(cin, content);

    ofstream localOutput(localFile);
    localOutput << content << endl;
    localOutput.close();
    cout << "Local file created: " << localFile << endl;

    string hdfsFile = directory + "/" + localFile;

    pauseDemo();

    cout << "\nUploading the local file to HDFS..." << endl;
    if (!hdfs.put(localFile, hdfsFile))
        return 1;

    cout << "\n";
    hdfs.list(directory);

    pauseDemo();

    cout << "\nReading the file from HDFS:" << endl;
    hdfs.read(hdfsFile);

    pauseDemo();

    cout << "\nEnter a filename for the downloaded copy [downloaded.txt]: ";
    getline(cin, downloadFile);
    if (downloadFile.empty())
        downloadFile = "downloaded.txt";

    if (hdfs.get(hdfsFile, downloadFile)) {
        cout << "Downloaded file content:" << endl;
        ifstream downloadedInput(downloadFile);
        cout << downloadedInput.rdbuf();
    }

    pauseDemo();

    cout << "\nDelete the file from HDFS? [y/n]: ";
    string choice;
    getline(cin, choice);
    if (choice == "y" || choice == "Y") {
        hdfs.remove(hdfsFile);
        hdfs.list(directory);
    }

    cout << "\nFinal HDFS status:" << endl;
    hdfs.status();
    cout << "\nLab 5 demonstration completed." << endl;
    return 0;
}
