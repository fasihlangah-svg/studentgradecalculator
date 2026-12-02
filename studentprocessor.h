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
    static void writeResults(
        const std::vector<Person>& passing,
        const std::vector<Person>& failing,
        const std::string& passingFile,
        const std::string& failingFile
    );
};
