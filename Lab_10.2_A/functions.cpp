#include "functions.h"
#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>

using namespace std;

string specStr[3] = { u8"ІК", u8"РІ", u8"МН" };

int VisibleLength(const string& s) {
    int len = 0;
    for (size_t i = 0; i < s.length(); i++)
        if ((s[i] & 0xC0) != 0x80) len++;
    return len;
}

void Create(Student* s, const int N)
{
    for (int i = 0; i < N; i++)
    {
        cout << u8"\nСтудент №" << i + 1 << ":\n";

        cin.get();
        cin.sync();

        cout << u8"   Прізвище: ";
        getline(cin, s[i].prizv);

        cout << u8"   Курс (1–4): ";
        cin >> s[i].kurs;

        int ispec;
        cout << u8"   Спеціальність (0–ІК, 1–РІ, 2–МН): ";
        cin >> ispec;
        if (ispec < 0 || ispec > 2) ispec = 0;
        s[i].spec = (Spec)ispec;

        cout << u8"   Оцінка з фізики: ";
        cin >> s[i].fiz;

        cout << u8"   Оцінка з математики: ";
        cin >> s[i].mat;

        cout << u8"   Оцінка з інформатики: ";
        cin >> s[i].inf;
    }
}

void Print(Student* s, const int N)
{
    cout << u8"=========================================================================\n";
    cout << u8"| № |    Прізвище    | Курс | Спец. | Фізика | Математика | Інформатика |\n";
    cout << u8"-------------------------------------------------------------------------\n";

    for (int i = 0; i < N; i++)
    {
        int padName = static_cast<int>(s[i].prizv.length()) - VisibleLength(s[i].prizv);
        int padSpec = static_cast<int>(specStr[s[i].spec].length()) - VisibleLength(specStr[s[i].spec]);

        cout << "| " << setw(1) << i + 1
            << " | " << setw(14 + padName) << left << s[i].prizv
            << " | " << setw(4) << left << s[i].kurs
            << " | " << setw(7 + padSpec - 2) << left << specStr[s[i].spec]
            << " | " << setw(6) << s[i].fiz
            << " | " << setw(10) << s[i].mat
            << " | " << setw(11) << s[i].inf
            << " |\n";
    }
    cout << u8"=========================================================================\n";
}

// Порівняння студентів
bool Less(const Student& a, const Student& b)
{
    if (a.inf < b.inf) return true;
    if (a.inf > b.inf) return false;

    double avgA = (a.fiz + a.mat + a.inf) / 3.0;
    double avgB = (b.fiz + b.mat + b.inf) / 3.0;

    if (avgA < avgB) return true;
    if (avgA > avgB) return false;

    return a.prizv < b.prizv;
}

// Фізичне сортування
void SortPhysical(Student* s, int N)
{
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if (!Less(s[j], s[j + 1]))
                swap(s[j], s[j + 1]);
}
// Індексне сортування
void BuildIndexArray(int* index, Student* s, int N)
{
    for (int i = 0; i < N; i++)
        index[i] = i;

    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
        {
            int a = index[j];
            int b = index[j + 1];

            if (!Less(s[a], s[b]))
                swap(index[j], index[j + 1]);
        }
}

// Бінарний пошук
int BinSearch(int* index, Student* s, int N,
    string prizv, double avg, int third)
{
    int L = 0, R = N - 1;

    while (L <= R)
    {
        int mid = (L + R) / 2;
        Student& st = s[index[mid]];

        int thirdM = st.inf;
        double avgM = (st.fiz + st.mat + st.inf) / 3.0;

        if (third == thirdM &&
            fabs(avg - avgM) < 0.0001 &&
            prizv == st.prizv)
            return index[mid];

        if (third < thirdM ||
            (third == thirdM && avg < avgM) ||
            (third == thirdM && fabs(avg - avgM) < 0.0001 && prizv < st.prizv))
        {
            R = mid - 1;
        }
        else
            L = mid + 1;
    }
    return -1;
}