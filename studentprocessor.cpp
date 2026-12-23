#include  "studentprocessor.h"

#include <algorithm>
#include <fstream>
#include <stdexcept>

bool StudentProcessor::compareStudents(
    const Person& a,
    const Person& b
) {
    if (a.getSurname() == b.getSurname()) {
        return a.getName() < b.getName();
    }

    return a.getSurname() < b.getSurname();
}
