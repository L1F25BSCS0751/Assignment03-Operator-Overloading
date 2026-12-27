
// Error: no match for 'operator<<'

// Reason: operator<< must be a friend and not a member of Data because
// the left operand is cout (ostream), not an object of Data. A friend
// function can access the private members of Data.

#include <iostream>
#include <fstream>
#include <string>
using namespace std;
class Data
{
private:
    int gb;
    int mb;
    void fix();

public:
    Data(int gb = 0, int mb = 0);
    Data operator+(const Data &d) const;
    bool operator>(const Data &d) const;
    friend ostream &operator<<(ostream &out, const Data &d);
    friend istream &operator>>(istream &in, Data &d);
};
void Data::fix()
{
    gb = gb + mb / 1024;
    mb = mb % 1024;
}
Data::Data(int gb, int mb)
{
    this->gb = gb;
    this->mb = mb;
    fix();
}
Data Data::operator+(const Data &d) const
{
    int mb1 = 0;
    int gb1 = 0;
    gb1 = gb + d.gb;
    mb1 = mb + d.mb;
    Data d1(gb1, mb1);
    return d1;
}
bool Data::operator>(const Data &d) const
{
    int gb1 = 0;
    gb1 = (gb * 1024) + mb;
    int gb2 = 0;
    gb2 = (d.gb * 1024) + d.mb;
    if (gb1 > gb2)
    {
        return true;
    }
    else
    {
        return false;
    }
}
ostream &operator<<(ostream &out, const Data &d)
{
    out << d.gb << " GB " << d.mb << " MB";
    return out;
}
istream &operator>>(istream &in, Data &d)
{
    in >> d.gb >> d.mb;
    d.fix();
    return in;
}
int main()
{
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
    int days=0;
    cout<<"How Many Days?";
    cin>>days;
    Data *d2=new Data[days];
    for(int i=0;i<days;i++){
        cout<<"Day"<<i+1<<"usage(GB MB):";
        cin>>d2[i];
    }
    Data total;
    for(int i=0;i<days;i++){
        total=total+d2[i];
    }
    //Highest Usage:-
    int d1=1;
    Data highest=d2[0];
    for (size_t i = 0; i < days; i++)
    {
        if(d2[i]>highest){
            highest=d2[i];
            d1=i+1;
        }
        
    }
    ofstream op1;
    op1.open("usage.txt");
    if(op1.is_open()){
        for(int i=0;i<days;i++){
            op1<<"Day"<< i+1<<":-"<<d2[i]<<endl;
        }
        op1<<"Total:"<<total<<endl;
        op1<<"Highest:"<<"Day"<<d1;
    }
    return 0;
}
  


