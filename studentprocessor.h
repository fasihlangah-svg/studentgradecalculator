#pragma once

#include "person.h"

#include <vector>
#include <list>
#include <deque>
#include <string>
#include <algorithm>
#include <iterator>
#include <utility>
#include <type_traits>
#include <fstream>
#include <stdexcept>

class StudentProcessor {
public:
    static bool compareStudents(
        const Person& a,
        const Person& b
    );

    template <typename Container>
static bool readFromFile(
    Container& students,
    const std::string& filename
) {
    std::ifstream file(filename);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Could not open file: " + filename
        );
    }

    students.clear();

    Person student;

    while (file >> student) {
        students.push_back(student);
    }

    if (!file.eof()) {
        throw std::runtime_error(
            "Error reading file: " + filename
        );
    }

    return true;
}

    template <typename Container>
static void sortStudents(Container& students) {
    if constexpr (std::is_same_v<Container, std::list<Person>>) {
        students.sort(compareStudents);
    } else {
        std::sort(
            students.begin(),
            students.end(),
            compareStudents
        );
    }
}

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

        template <typename Container>
    static void splitStudentsMove(
        Container& students,
        Container& failing
    ) {
        failing.clear();

        auto it = students.begin();

        while (it != students.end()) {
            if (it->calculateAverage() < 5.0) {
                failing.push_back(std::move(*it));
                it = students.erase(it);
            } else {
                ++it;
            }
        }
    }
    template <typename Container>
static void writeResults(
    const Container& passing,
    const Container& failing,
    const std::string& passingFile,
    const std::string& failingFile
) {
    std::ofstream passingOutput(passingFile);

    if (!passingOutput.is_open()) {
        throw std::runtime_error(
            "Could not open passing-students output file: " + passingFile
        );
    }

    std::ofstream failingOutput(failingFile);

    if (!failingOutput.is_open()) {
        throw std::runtime_error(
            "Could not open failing-students output file: " + failingFile
        );
    }

    for (const Person& student : passing) {
        passingOutput << student << '\n';
    }

    for (const Person& student : failing) {
        failingOutput << student << '\n';
    }

    if (!passingOutput || !failingOutput) {
        throw std::runtime_error(
            "Error writing student results to files."
        );
    }
}

};

