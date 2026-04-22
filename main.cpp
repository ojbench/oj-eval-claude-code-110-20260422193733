#include <iostream>
#include <cstdlib>
#include <cstdio>

using namespace std;

const int month_days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

class Date
{
private:
    int _year;
    int _month;
    int _day;

    bool is_leap(int y) const {
        return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    }

    int get_month_days(int y, int m) const {
        if (m == 2 && is_leap(y)) return 29;
        return month_days[m];
    }

    bool is_valid(int y, int m, int d) const {
        if (y < 1 || m < 1 || m > 12 || d < 1) return false;
        if (d > get_month_days(y, m)) return false;
        return true;
    }

    // Convert date to total days since 1-1-1
    long long to_days() const {
        long long total = 0;
        for (int i = 1; i < _year; ++i) {
            total += is_leap(i) ? 366 : 365;
        }
        for (int i = 1; i < _month; ++i) {
            total += get_month_days(_year, i);
        }
        total += _day;
        return total;
    }

    // Convert total days back to date
    void from_days(long long days) {
        _year = 1;
        while (true) {
            int year_days = is_leap(_year) ? 366 : 365;
            if (days <= year_days) break;
            days -= year_days;
            _year++;
        }
        _month = 1;
        while (true) {
            int m_days = get_month_days(_year, _month);
            if (days <= m_days) break;
            days -= m_days;
            _month++;
        }
        _day = (int)days;
    }

public:
    Date() : _year(1900), _month(1), _day(1) {}

    Date(int yy, int mm, int dd) {
        if (is_valid(yy, mm, dd)) {
            _year = yy;
            _month = mm;
            _day = dd;
        } else {
            _year = 1900;
            _month = 1;
            _day = 1;
        }
    }

    Date& operator++() {
        long long d = to_days();
        from_days(d + 1);
        return *this;
    }

    Date operator++(int) {
        Date tmp = *this;
        ++(*this);
        return tmp;
    }

    Date& operator--() {
        long long d = to_days();
        from_days(d - 1);
        return *this;
    }

    Date operator--(int) {
        Date tmp = *this;
        --(*this);
        return tmp;
    }

    Date operator+(int days) const {
        Date res = *this;
        long long d = res.to_days();
        res.from_days(d + days);
        return res;
    }

    Date operator-(int days) const {
        Date res = *this;
        long long d = res.to_days();
        res.from_days(d - days);
        return res;
    }

    bool operator<(const Date& other) const {
        if (_year != other._year) return _year < other._year;
        if (_month != other._month) return _month < other._month;
        return _day < other._day;
    }

    long long operator-(const Date& other) const {
        long long d1 = to_days();
        long long d2 = other.to_days();
        return abs(d1 - d2);
    }

    void out() const {
        printf("%d-%d-%d\n", _year, _month, _day);
    }

    friend ostream& operator<<(ostream& os, const Date& d) {
        os << d._year << "-" << d._month << "-" << d._day;
        return os;
    }
};

void Test()
{
    int op;
    if (!(cin >> op)) return;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << endl;
        cout << d1 << endl;
        cout << d2 << endl;
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        if (cin >> yy >> mm >> dd) {
            Date d0(yy, mm, dd);
            for (int i=0;i<5;++i) cout << ++d0 << endl; //(++d0).out();
            for (int i=0;i<5;++i) cout << d0++ << endl; //(d0++).out();
            for (int i=0;i<5;++i) cout << d0-- << endl; //(d0--).out();
            for (int i=0;i<2;++i) cout << --d0 << endl; //(--d0).out();
            cout << d0 << endl;
            //d0.out();
        }
    }
    if (op == 3 || op == 0)
    {
        if (cin >> yy >> mm >> dd) {
            Date d0(yy, mm, dd);
            cout << d0 + 100 << endl;
            // (d0+100).out();
            cout << d0 - 1000 << endl;
            // (d0-1000).out();
        }
    }
    if (op == 4 || op == 0)
    {
        if (cin >> yy >> mm >> dd) {
            Date d0(yy, mm, dd);
            Date d1(2020, 12, 21);
            cout << (d0 < d1) << endl;
        }
    }
    if (op == 5 || op == 0)
    {
        if (cin >> yy >> mm >> dd) {
            Date d0(yy, mm, dd);
            Date d1(1912, 6, 23);
            cout << d0 - d1 << endl;
        }
    }
}

int main()
{
    Test();
    return 0;
}
