#include <iostream>
#include <string>
#include "addressbook.pb.h"

// Function to serialize an address book object to a string
std::string serializeAddressBook(const tutorial::AddressBook& addressBook) {
    std::string serializedData;
    addressBook.SerializeToString(&serializedData);
    return serializedData;
}

// Function to deserialize an address book object from a string
bool deserializeAddressBook(const std::string& serializedData, tutorial::AddressBook& addressBook) {
    return addressBook.ParseFromString(serializedData);
}

int main() {
    // Create an address book object
    tutorial::AddressBook addressBook;

    // Add a person to the address book
    tutorial::Person* person = addressBook.add_person();
    person->set_name("John Doe");
    person->set_email("john.doe@example.com");

    // Add a phone number to the person
    tutorial::Person::PhoneNumber* phoneNumber = person->add_phone();
    phoneNumber->set_number("123-456-7890");
    phoneNumber->set_type(tutorial::Person::PhoneNumber::MOBILE);

    // Serialize the address book object to a string
    std::string serializedData = serializeAddressBook(addressBook);

    // Deserialize the address book object from the string
    tutorial::AddressBook deserializedAddressBook;
    if (deserializeAddressBook(serializedData, deserializedAddressBook)) {
        // Print the deserialized address book object
        std::cout << "Deserialized Address Book:" << std::endl;
        for (const auto& person : deserializedAddressBook.person()) {
            std::cout << "Name: " << person.name() << std::endl;
            std::cout << "Email: " << person.email() << std::endl;
            for (const auto& phoneNumber : person.phone()) {
                std::cout << "Phone Number: " << phoneNumber.number() << std::endl;
                std::cout << "Phone Type: " << phoneNumber.type() << std::endl;
            }
        }
    } else {
        std::cerr << "Error deserializing address book." << std::endl;
    }

    return 0;
}