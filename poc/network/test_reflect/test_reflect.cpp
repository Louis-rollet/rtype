#include <iostream>
#include <asio.hpp>
#include "header.hpp"

struct Person {
    std::string first_name;
    std::string last_name;
    rfl::Timestamp<"%Y-%m-%d"> birthday;
    std::vector<Person> children;
};

int main() {
    const auto person = Person{
        .first_name = "John",
        .last_name = "Doe",
        .birthday = rfl::Timestamp<"%Y-%m-%d">("2000-01-01"),
        .children = {
            Person{
                .first_name = "Jane",
                .last_name = "Doe",
                .birthday = rfl::Timestamp<"%Y-%m-%d">("2020-01-01"),
                .children = {}
            }
        }
    };
    const auto bytes = rfl::flexbuf::write(person);
    std::cout << "[DEBUG] Serialized Person to bytes: ";
    std::cout << std::hex;
    for (char b : bytes) {
        std::cout << static_cast<int>(b) << " ";
    }
    std::cout << std::endl;

    const rfl::Result<Person> result = rfl::flexbuf::read<Person>(bytes);
    if (!result) {
        std::cerr << "[ERROR] Failed to deserialize Person." << std::endl;
        return 1;
    }

    const auto deserialized_person = result.value();
    std::cout << "[DEBUG] Deserialized Person: " << std::endl;
    std::cout << "First Name: " << deserialized_person.first_name << std::endl;
    std::cout << "Last Name: " << deserialized_person.last_name << std::endl;
}