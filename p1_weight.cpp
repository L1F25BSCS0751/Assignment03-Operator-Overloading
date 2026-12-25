// Answer 1: operator+ is written with const at the end because it
// cannot modify the calling object.

// Answer 2: operator<< is a friend function because in cout << rice,
// cout (ostream object) is on the left side of <<, not the Weight object.
// Friend allows it to access the private members of Weight.

#include <iostream> 
using namespace std;

class Weight {
private:
    int kg;
    int grams;
    void fix();
public:
    Weight(int kg = 0, int grams = 0);
    Weight operator+(const Weight& w) const;
    friend ostream& operator<<(ostream& out, const Weight& w);
};

void Weight::fix() {
    kg = kg + grams/1000;                          // (a)
    grams = grams%1000;                            // (b)
}

Weight::Weight(int kg, int grams) {
    this->kg = kg;
    this->grams = grams;                            // (c)
    fix();
}

Weight Weight::operator+(const Weight & w ) const {       // (d)
    Weight result(kg + w.kg, grams+ w.grams);          // (e)
    return result;
}

ostream & operator<<(ostream& out, const Weight& w) {   // (f)
    out << w.kg << " kg " << w.grams << " g";
    return out;                                 // (g)
}

int main() {
    Weight rice(5, 750);
    Weight sugar(2, 400);
    Weight flour(0, 2500);
    cout << "Rice: " << rice << endl;
    cout << "Sugar: " << sugar << endl;
    cout << "Flour: " << flour << endl;
    cout << "Rice + Sugar = " << rice + sugar << endl;
    Weight total = rice + sugar + flour;
    cout << "Total = " << total << endl;
    return 0;
}
