#pragma once
#include "student.h"

int VisibleLength(const std::string& s);
void Create(Student* s, const int N);
void Print(Student* s, const int N);
void SortPhysical(Student* s, int N);
void BuildIndexArray(int* index, Student* s, int N);
int BinSearch(int* index, Student* s, int N,
    std::string prizv, double avg, int third);