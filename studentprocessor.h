#pragma once

#include "person.h"

#include <vector>
#include <list>
#include <deque>
#include <string>
#include <algorithm>
#include <iterator>
#include <utility>

class StudentProcessor {
public:
    static bool compareStudents(
        const Person& a,
        const Person& b
    );

    static bool readFromFile(
        std::vector<Person>& students,
        const std::string& filename
    );

    static void sortStudents(
        std::vector<Person>& students
    );
template <typename Container>
static void splitStudents(
    const Container& students,
    Container& passing,
    Container& failing
) {
    passing.clear();
    failing.clear();

    for (const Person& student : students) {
        if (student.calculateAverage() < 5.0) {
            failing.push_back(student);
        } else {
            passing.push_back(student);
        }
    }
}

    static void writeResults(
        const std::vector<Person>& passing,
        const std::vector<Person>& failing,
        const std::string& passingFile,
        const std::string& failingFile
    );
};