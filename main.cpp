#include <iostream> 
#include <fstream>  
#include <vector>   
#include <string> 
using namespace std;

const int SIZE = 10;
char shipBoard[SIZE][SIZE];
char aimBoard[SIZE][SIZE]; 

void createBoard() {
    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++) {
            shipBoard[i][j] = '.';
            aimBoard[i][j] = '.';
        }
    }
}

bool controlCoordinate(int row, int column){
    if (row < 0 || row >= SIZE)
        return false;

    if (column < 0 || column >= SIZE)
        return false;
    return true;
}

void shipLocation(char letter, int length) {
    while (true) {
        string input, direction;

        cout << letter << " gemisinin baslangic koordinatini girin (ornek: A1): ";
        cin >> input;
        int row = toupper(input[0]) - 'A';
        int column = stoi(input.substr(1)) - 1;

        if (!controlCoordinate(row, column)) {
            cout << "Baslangic koordinati gecersiz. Tekrar girin\n";
            continue;
        }

        cout << "Yon girin (up, down, left, right): ";
        cin >> direction;

        vector<pair<int, int>> coordinates;
        bool control = true;

        for (int i = 0; i < length; i++) {
            int newRow = row, newColumn = column;

            if (direction == "up") newRow -= i;
            else if (direction == "down") newRow += i;
            else if (direction == "left") newColumn -= i;
            else if (direction == "right") newColumn += i;
            else {
                cout << "Yon gecersiz. Tekrar girin (up, down, left, right)\n";
                control = false;
                break;
            }

            if (!controlCoordinate(newRow, newColumn) || shipBoard[newRow][newColumn] != '.') {
                cout << "Koordinat dolu veya gecersiz. Tekrar girin.\n";
                control = false;
                break;
            }

            coordinates.push_back({newRow, newColumn});
        }

        if (control) {
            for (int i = 0; i < coordinates.size(); i++) {
                int row = coordinates[i].first;
                int column = coordinates[i].second;
                shipBoard[row][column] = letter;
            }
        break;
}
    }
}

void writeToFile(const string& fileName, char board[SIZE][SIZE]) {
    ofstream file(fileName);
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            file << board[i][j];
        }
        file << endl;
    }
    file.close();
}

void printAimBoard() {
    cout << "AimBoard:\n ";

    for (int j = 0; j < SIZE; j++) {
        cout << j + 1 << ' ';
    }
    cout << endl;

    for (int i = 0; i < SIZE; i++) {
        cout << char('A' + i) << "  ";
        for (int j = 0; j < SIZE; j++) {
            cout << aimBoard[i][j] << ' ';
        }
        cout << endl;
    }
}

void attack() {
    string input;
    int row, column;

    while (true) {
        cout << "Saldirmak istediginiz koordinati girin (ornek: A1): ";
        cin >> input;

        row = toupper(input[0]) - 'A';
        column = stoi(input.substr(1)) - 1;

        if (controlCoordinate(row, column))
            break;
        cout << "Koordinat gecersiz. Tekrar girin.\n";
    }

    if (shipBoard[row][column] != '.' && shipBoard[row][column] != '0') {
        cout << "Gemi vuruldu." << endl;
        aimBoard[row][column] = '0';   
        shipBoard[row][column] = '0';   
    } else {
        cout << "Gemi bulunamadi." << endl;
        aimBoard[row][column] = 'x'; 
    }

    writeToFile( "1stships.txt",shipBoard);
    writeToFile( "2ndaim.txt", aimBoard);

    printAimBoard(); 

}

bool gameOver() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (shipBoard[i][j] != '.' && shipBoard[i][j] != '0') {
                return false; 
            }
        }
    }
    return true; 
}

int main() {
    createBoard();
    writeToFile("1stships.txt", shipBoard);

    vector<tuple<char, int, int>> ships = {
        {'A', 5, 1},
        {'B', 4, 1},
        {'C', 3, 2},
        {'D', 2, 2},
        {'E', 1, 3}
    };

    for (const auto& [letter, length, count] : ships) {
        for (int i = 0; i < count; ++i) {
            shipLocation(letter, length);
            writeToFile("1stships.txt", shipBoard);
        }
    }

    while (!gameOver()) {
        attack();
    }
    cout << "\nTum gemiler vuruldu.";
    remove("1stships.txt");
    remove("2ndaim.txt");
    return 0;
}