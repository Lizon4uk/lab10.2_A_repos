#pragma once
#include <string>

enum Spec {
    IK,   // ІК
    RI,   // РІ
    MN    // МН
};

extern std::string specStr[3];

struct Student
{
    std::string prizv;
    int kurs;
    Spec spec;
    int fiz;
    int mat;
    int inf;
};