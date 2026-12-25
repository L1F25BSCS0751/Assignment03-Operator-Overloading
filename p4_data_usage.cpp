
// Error: no match for 'operator<<'

// Reason: operator<< must be a friend and not a member of Data because
// the left operand is cout (ostream), not an object of Data. A friend
// function can access the private members of Data.

#include <iostream>
#include <fstream>
using namespace std;

class Data {
private:
    int gb;
    int mb;

    void fix();

public:
    Data(int gb = 0, int mb = 0);
    Data operator+(const Data& d) const;
    bool operator>(const Data& d) const;

    friend ostream& operator<<(ostream& out, const Data& d);
    friend istream& operator>>(istream& in, Data& d);
};

void Data::fix() {
    gb = gb + mb / 1024;
    mb = mb % 1024;
}

Data::Data(int gb, int mb) {
    this->gb = gb;
    this->mb = mb;
    fix();
}

Data Data::operator+(const Data& d) const {
    return Data(gb + d.gb, mb + d.mb);
}

bool Data::operator>(const Data& d) const {
    int total1 = gb * 1024 + mb;
    int total2 = d.gb * 1024 + d.mb;

    return total1 > total2;
}

ostream& operator<<(ostream& out, const Data& d) {
    out << d.gb << " GB " << d.mb << " MB";
    return out;
}

istream& operator>>(istream& in, Data& d) {
    in >> d.gb >> d.mb;
    d.fix();
    return in;
}
int main() {
    Data a(1, 500);
    Data b(0, 700);
    Data c(0, 2100);
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl;
    cout << "a + b = " << a + b << endl;
    cout << "a > b : " << (a > b ? "Yes" : "No") << endl;
    cout << "a > c : " << (a > c ? "Yes" : "No") << endl;

    // ---- Part B: write your code below this line ----

    int days;

    cout << "How many days? ";
    cin >> days;

    Data* usage = new Data[days];

    Data total;
    int highestDay = 0;

    for (int i = 0; i < days; i++) {
        cout << "Day " << i + 1 << " usage (GB MB): ";
        cin >> usage[i];

        total = total + usage[i];

        if (i == 0 || usage[i] > usage[highestDay]) {
            highestDay = i;
        }
    }

    ofstream fout("usage.txt");

    for (int i = 0; i < days; i++) {
        fout << "Day " << i + 1 << ": " << usage[i] << endl;
    }

    fout << "Total: " << total << endl;
    fout << "Highest: Day " << highestDay + 1 << endl;

    fout.close();

    delete[] usage;

 // Error: operator<< must have exactly one argument when declared as a member function.

// Reason: operator<< must be a friend because the left operand is ostream,
// not a Data object. Friend allows it to access private members of Data.

    return 0;
}
