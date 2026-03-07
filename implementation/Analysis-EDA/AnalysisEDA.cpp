/*
 * AnalysisEDA.cpp
 *
 * This file contains the implementation of the simulator.
 */

#include "AnalysisEDA.h"
#include "Circuit/Circuit.h"
#include <iostream>
#include <unordered_map>

void printValueArray(const std::vector<std::vector<Logic>>& elementValues) {
    for (size_t i = 0; i < elementValues.size(); i++) {
        for (size_t j = 0; j < elementValues[i].size(); j++) {
            std::cout << elementValues[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int unsignedToInt(const unsigned long int unsignedInt) {
    const int Int = static_cast<int>(unsignedInt);
    return Int;
}


Logic simulateAND(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    // std::cout << "Simulating AND gate: " << ele.getName() << std::endl;
    // Get the input values
    Logic in0 = Logic::logicX;
    Logic in1 = Logic::logicX;
    const auto& inNets = ele.getInNets();
    // std::cout << "Input net 0 ID: " << inNets[0]->getId() << ", substr(1, 1): " << inNets[0]->getName().substr(1, 1) << std::endl;
    // std::cout << "Input net 1 ID: " << inNets[1]->getId() << ", substr(1, 1): " << inNets[1]->getName().substr(1, 1) << std::endl;
    if(inNets[0]->getName().substr(1, 1) == "0") {
        // if(currentTimeStep >= unsignedToInt(inputData.size())) {
        //     std::cerr << "Current time step " << currentTimeStep << " is out of bounds for input data size " << inputData.size() << std::endl;
        //     return Logic::logicX;
        // } else if(inNets[0]->getName().back() - '1' >= inputData[currentTimeStep].size()) {
        //     std::cerr << "Input net ID " << inNets[0]->getName().back() - '1' << ", " << inNets[0]->getName() << " is out of bounds for input data size " << inputData[currentTimeStep].size() << std::endl;
        //     return Logic::logicX;
        // }
        in0 = inputData[currentTimeStep][inNets[0]->getName().back() - '1'];
    } else {
        // if(inNets[0]->getInElement() == nullptr) {
        //     std::cerr << "Input net 0 does not have an inElement" << std::endl;
        //     return Logic::logicX;
        // } else if(currentTimeStep >= unsignedToInt(elementValues[inNets[0]->getInElement()->getId()].size())) {
        //     std::cerr << "Current time step " << currentTimeStep << " is out of bounds for element values size " << elementValues[inNets[0]->getInElement()->getId()].size() << std::endl;
        //     return Logic::logicX;
        // } else if(inNets[0]->getInElement()->getId() >= elementValues.size()) {
        //     std::cerr << "Input net 0 inElement ID " << inNets[0]->getInElement()->getId() << " is out of bounds for element values size " << elementValues.size() << std::endl;
        //     return Logic::logicX;
        // }
        in0 = elementValues[inNets[0]->getInElement()->getId()][currentTimeStep];
    }
    if(inNets[1]->getName().substr(1, 1) == "0") {
        // if(currentTimeStep >= unsignedToInt(inputData.size())) {
        //     std::cerr << "Current time step " << currentTimeStep << " is out of bounds for input data size " << inputData.size() << std::endl;
        //     return Logic::logicX;
        // } else if(inNets[1]->getName().back() - '1' >= inputData[currentTimeStep].size()) {
        //     std::cerr << "Input net ID " << inNets[1]->getName().back() - '1' << ", " << inNets[1]->getName() << " is out of bounds for input data size " << inputData[currentTimeStep].size() << std::endl;
        //     return Logic::logicX;
        // }
        in1 = inputData[currentTimeStep][inNets[1]->getName().back() - '1'];
    } else {
        // if(inNets[1]->getInElement() == nullptr) {
        //     std::cerr << "Input net 1 does not have an inElement" << std::endl;
        //     return Logic::logicX;
        // } else if(currentTimeStep >= unsignedToInt(elementValues[inNets[1]->getInElement()->getId()].size())) {
        //     std::cerr << "Current time step " << currentTimeStep << " is out of bounds for element values size " << elementValues[inNets[1]->getInElement()->getId()].size() << std::endl;
        //     return Logic::logicX;
        // } else if(inNets[1]->getInElement()->getId() >= elementValues.size()) {
        //     std::cerr << "Input net 1 inElement ID " << inNets[1]->getInElement()->getId() << " is out of bounds for element values size " << elementValues.size() << std::endl;
        //     return Logic::logicX;
        // }
        in1 = elementValues[inNets[1]->getInElement()->getId()][currentTimeStep];
    }

    // Simulate the gate
    if (in0 == Logic::logic1 && in1 == Logic::logic1) return Logic::logic1;
    else return Logic::logic0;
}

Logic simulateOR(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    // std::cout << "Simulating OR gate: " << ele.getName() << std::endl;
    // Get the input values
    Logic in0 = Logic::logicX;
    Logic in1 = Logic::logicX;
    const auto& inNets = ele.getInNets();
    if(inNets[0]->getName().substr(1, 1) == "0") {
        in0 = inputData[currentTimeStep][inNets[0]->getName().back() - '1'];
    } else {
        in0 = elementValues[inNets[0]->getInElement()->getId()][currentTimeStep];
    }
    if(inNets[1]->getName().substr(1, 1) == "0") {
        in1 = inputData[currentTimeStep][inNets[1]->getName().back() - '1'];
    } else {
        in1 = elementValues[inNets[1]->getInElement()->getId()][currentTimeStep];
    }

    // Simulate the gate
    if (in0 == Logic::logic1 || in1 == Logic::logic1) return Logic::logic1;
    else return Logic::logic0;
}

Logic simulateNOT(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    // std::cout << "Simulating NOT gate: " << ele.getName() << std::endl;
    // Get the input value
    Logic in0 = Logic::logicX;
    const auto& inNets = ele.getInNets();
    if(inNets[0]->getName().substr(1, 1) == "0") {
        in0 = inputData[currentTimeStep][inNets[0]->getName().back() - '1'];
    } else {
        in0 = elementValues[inNets[0]->getInElement()->getId()][currentTimeStep];
    }

    // Simulate the gate
    if(in0 == Logic::logic1) return Logic::logic0;
    else if(in0 == Logic::logic0) return Logic::logic1;
    else return Logic::logicX;
}


Logic simulateElement(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    ElementType type = ele.getElementInfo()->getType();
    switch (type) {
    case ElementType::And:
        return simulateAND(ele, currentTimeStep, inputData, elementValues);
        case ElementType::Or:
        return simulateOR(ele, currentTimeStep, inputData, elementValues);
        break;
    case ElementType::Not:
        return simulateNOT(ele, currentTimeStep, inputData, elementValues);
        break;
    case ElementType::Dff:
        //
        break;
    case ElementType::TopLevelCell:
        //
        break;
    default:
        std::cerr << "Unknown element type: " << type << std::endl;
        break;
    }
    return Logic::logicX;
}

void AnalysisEDA::run() {
    //std::cout << __PRETTY_FUNCTION__ << " is not implemented!" << std::endl;

    // Todo: Implement the simulator here
    std::unordered_map<const Element*, Logic> elementValuesOld;
    
    std::vector<std::vector<Logic>> elementValues(unsignedToInt(circuit->getAllElements().back()->getId()) + 1, std::vector<Logic>(unsignedToInt(inputData.size()), Logic::logicX));




    for(int currentTimeStep = 0; currentTimeStep < unsignedToInt(inputData.size()); currentTimeStep++) {
        //printValueArray(elementValues);
        for (const Element* element : circuit->getAllElements()) {
            elementValues[element->getId()][currentTimeStep] = simulateElement(*element, currentTimeStep, inputData, elementValues);
        }
        std::cout << currentTimeStep << ": " << circuit->getAllNets().back()->getName()  << ": " << elementValues[circuit->getAllNets().back()->getInElement()->getId()][currentTimeStep] << std::endl;
    }
    //printValueArray(elementValues);


    #if false
        /*
            * The following code shows some exemplary usage of the API
            */

        // Iterate all elements:
        for (const Element* element : circuit->getAllElements()) {
            std::cout << element->getName() << std::endl;
        }

        // Iterate all nets:
        for(const Net* net: circuit->getAllNets()) {
            std::cout << net->getName();
            if (net->getInElement() == nullptr)
                std::cout << " (primary input)";
            if (net->getOutElements()[0] == nullptr)
                std::cout << " (primary output)";
            std::cout << std::endl;
        }

        // Iterate all time steps:
        for (const std::vector<Logic>& timeStep : inputData) {
            for (const Logic& value : timeStep) {
                std::cout << value << " ";
            }
            std::cout << std::endl;
        }
    #endif
}