// Answer 1: The const at the end of operator+ guarantees that calling the operator will not modify the left-hand side object (*this), allowing it to be used safely on const Weight objects as well.
// Answer 2: In cout << rice, the left-hand operand is cout (an ostream object), not a Weight object. A member function would require the Weight object to be on the left, so operator<< must be a non-member friend function to access private members while keeping ostream on the left.

#include <iostream>
using namespace std;

class Weight {
private:
    int kg;
    int grams;
    void fix();
public:
    Weight(int kg = 0, int grams = 0);
    Weight operator+(const Weight &w) const;
    friend ostream& operator<<(ostream &out, const Weight &w);
};

void Weight::fix() {
    kg = kg + grams / 1000;                        // (a)
    grams = grams % 1000;                          // (b)
}

Weight::Weight(int kg, int grams) {
    this->kg = kg;
    this->grams = grams;                           // (c)
    fix();
}

Weight Weight::operator+(const Weight &w) const {  // (d)
    Weight result(kg + w.kg, grams + w.grams);     // (e)
    return result;
}

ostream& operator<<(ostream &out, const Weight &w) { // (f)
    out << w.kg << " kg " << w.grams << " g";
    return out;                                    // (g)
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
