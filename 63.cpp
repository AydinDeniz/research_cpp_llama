#include <iostream>
#include <fstream>
#include <vector>
#include <map>
#include <string>

// Enum to represent the type of data
enum class DataType {
    INT,
    FLOAT,
    STRING,
    OBJECT
};

// Struct to represent class metadata
struct ClassMetadata {
    std::string className;
    std::vector<std::string> memberNames;
    std::vector<DataType> memberTypes;
};

// Class to represent a binary serializer
class BinarySerializer {
public:
    // Function to serialize an object graph to a file
    void serialize(const std::string& filename, const std::vector<ClassMetadata>& classMetadata, const std::vector<void*>& objects) {
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Error opening file for writing." << std::endl;
            return;
        }

        // Write version number
        int version = 1;
        file.write(reinterpret_cast<const char*>(&version), sizeof(version));

        // Write class metadata
        int numClasses = classMetadata.size();
        file.write(reinterpret_cast<const char*>(&numClasses), sizeof(numClasses));
        for (const auto& metadata : classMetadata) {
            int classNameLength = metadata.className.length();
            file.write(reinterpret_cast<const char*>(&classNameLength), sizeof(classNameLength));
            file.write(metadata.className.c_str(), classNameLength);

            int numMembers = metadata.memberNames.size();
            file.write(reinterpret_cast<const char*>(&numMembers), sizeof(numMembers));
            for (int i = 0; i < numMembers; ++i) {
                int memberNameLength = metadata.memberNames[i].length();
                file.write(reinterpret_cast<const char*>(&memberNameLength), sizeof(memberNameLength));
                file.write(metadata.memberNames[i].c_str(), memberNameLength);

                int memberType = static_cast<int>(metadata.memberTypes[i]);
                file.write(reinterpret_cast<const char*>(&memberType), sizeof(memberType));
            }
        }

        // Write object graph
        int numObjects = objects.size();
        file.write(reinterpret_cast<const char*>(&numObjects), sizeof(numObjects));
        for (const auto& object : objects) {
            // Write object data (assuming a simple struct with an int and a float)
            int* intPtr = static_cast<int*>(object);
            float* floatPtr = static_cast<float*>(object + sizeof(int));
            file.write(reinterpret_cast<const char*>(intPtr), sizeof(int));
            file.write(reinterpret_cast<const char*>(floatPtr), sizeof(float));
        }
    }

    // Function to deserialize an object graph from a file
    void deserialize(const std::string& filename, std::vector<ClassMetadata>& classMetadata, std::vector<void*>& objects) {
        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            std::cerr << "Error opening file for reading." << std::endl;
            return;
        }

        // Read version number
        int version;
        file.read(reinterpret_cast<char*>(&version), sizeof(version));

        // Read class metadata
        int numClasses;
        file.read(reinterpret_cast<char*>(&numClasses), sizeof(numClasses));
        classMetadata.resize(numClasses);
        for (auto& metadata : classMetadata) {
            int classNameLength;
            file.read(reinterpret_cast<char*>(&classNameLength), sizeof(classNameLength));
            metadata.className.resize(classNameLength);
            file.read(&metadata.className[0], classNameLength);

            int numMembers;
            file.read(reinterpret_cast<char*>(&numMembers), sizeof(numMembers));
            metadata.memberNames.resize(numMembers);
            metadata.memberTypes.resize(numMembers);
            for (int i = 0; i < numMembers; ++i) {
                int memberNameLength;
                file.read(reinterpret_cast<char*>(&memberNameLength), sizeof(memberNameLength));
                metadata.memberNames[i].resize(memberNameLength);
                file.read(&metadata.memberNames[i][0], memberNameLength);

                int memberType;
                file.read(reinterpret_cast<char*>(&memberType), sizeof(memberType));
                metadata.memberTypes[i] = static_cast<DataType>(memberType);
            }
        }

        // Read object graph
        int numObjects;
        file.read(reinterpret_cast<char*>(&numObjects), sizeof(numObjects));
        objects.resize(numObjects);
        for (auto& object : objects) {
            // Read object data (assuming a simple struct with an int and a float)
            object = new char[sizeof(int) + sizeof(float)];
            file.read(object, sizeof(int) + sizeof(float));
        }
    }
};

int main() {
    BinarySerializer serializer;

    // Create class metadata
    std::vector<ClassMetadata> classMetadata = {
        {"MyClass", {"myInt", "myFloat"}, {DataType::INT, DataType::FLOAT}}
    };

    // Create object graph
    std::vector<void*> objects = {
        new char[sizeof(int) + sizeof(float)],
        new char[sizeof(int) + sizeof(float)]
    };

    // Initialize object data
    int* intPtr = static_cast<int*>(objects[0]);
    float* floatPtr = static_cast<float*>(objects[0] + sizeof(int));
    *intPtr = 10;
    *floatPtr = 20.5f;

    intPtr = static_cast<int*>(objects[1]);
    floatPtr = static_cast<float*>(objects[1] + sizeof(int));
    *intPtr = 30;
    *floatPtr = 40.5f;

    // Serialize object graph to file
    serializer.serialize("object_graph.bin", classMetadata, objects);

    // Deserialize object graph from file
    std::vector<ClassMetadata> deserializedClassMetadata;
    std::vector<void*> deserializedObjects;
    serializer.deserialize("object_graph.bin", deserializedClassMetadata, deserializedObjects);

    // Print deserialized object data
    for (const auto& object : deserializedObjects) {
        intPtr = static_cast<int*>(object);
        floatPtr = static_cast<float*>(object + sizeof(int));
        std::cout << "Int: " << *intPtr << ", Float: " << *floatPtr << std::endl;
    }

    return 0;
}