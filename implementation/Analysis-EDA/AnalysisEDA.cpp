/*
 * AnalysisEDA.cpp
 *
 * This file contains the implementation of the simulator.
 */

#include "AnalysisEDA.h"
#include "Circuit/Circuit.h"
#include <iostream>
#include <unordered_map>
#include <queue>

void printValueArray(const std::vector<std::vector<Logic>>& elementValues) {
    for (size_t i = 0; i < elementValues.size(); i++) {
        for (size_t j = 0; j < elementValues[i].size(); j++) {
            if (j == 0) {
                std::cout << "Index: " << i << ": ";
            }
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
    // Get the input values
    Logic in0 = Logic::logicX;
    Logic in1 = Logic::logicX;
    const auto& inNets = ele.getInNets();
    // std::cout << "Input net 0 ID: " << inNets[0]->getId() << ", substr(1, 1): " << inNets[0]->getName().substr(1, 1) << std::endl;
    // std::cout << "Input net 1 ID: " << inNets[1]->getId() << ", substr(1, 1): " << inNets[1]->getName().substr(1, 1) << std::endl;
    if(inNets[0]->getName().substr(1, 1) == "0") {
        // if(currentTimeStep >= unsignedToInt(inputData.size())) {
        //         std::cerr << "Current time step " << currentTimeStep << " is out of bounds for input data size " << inputData.size() << std::endl;
        //         return Logic::logicX;
        //     } else if(inNets[0]->getName().back() - '1' >= inputData[currentTimeStep].size()) {
        //             std::cerr << "Input net ID " << inNets[0]->getName().back() - '1' << ", " << inNets[0]->getName() << " is out of bounds for input data size " << inputData[currentTimeStep].size() << std::endl;
        //     return Logic::logicX;
        // }
        in0 = inputData[currentTimeStep][inNets[0]->getName().back() - '1'];
    } else {
        // if(inNets[0]->getInElement() == nullptr) {
        //     std::cerr << "Input net 0 does not have an inElement" << std::endl;
        //     return Logic::logicX;
        // } else if(currentTimeStep >= unsignedToInt(elementValues[inNets[0]->getInElement()->getId()].size())) {
        //         std::cerr << "Current time step " << currentTimeStep << " is out of bounds for element values size " << elementValues[inNets[0]->getInElement()->getId()].size() << std::endl;
        //         return Logic::logicX;
        //     } else if(inNets[0]->getInElement()->getId() >= elementValues.size()) {
        //             std::cerr << "Input net 0 inElement ID " << inNets[0]->getInElement()->getId() << " is out of bounds for element values size " << elementValues.size() << std::endl;
        //     return Logic::logicX;
        // }
        in0 = elementValues[inNets[0]->getInElement()->getId()][currentTimeStep];
    }
    if(inNets[1]->getName().substr(1, 1) == "0") {
        // if(currentTimeStep >= unsignedToInt(inputData.size())) {
        //         std::cerr << "Current time step " << currentTimeStep << " is out of bounds for input data size " << inputData.size() << std::endl;
        //     return Logic::logicX;
        // } else if(inNets[1]->getName().back() - '1' >= inputData[currentTimeStep].size()) {
        //     std::cerr << "Input net ID " << inNets[1]->getName().back() - '1' << ", " << inNets[1]->getName() << " is out of bounds for input data size " << inputData[currentTimeStep].size() << std::endl;
        //     return Logic::logicX;
        // }
        in1 = inputData[currentTimeStep][inNets[1]->getName().back() - '1'];
    } else {
        // if(inNets[1]->getInElement() == nullptr) {
        //         std::cerr << "Input net 1 does not have an inElement" << std::endl;
        //         return Logic::logicX;
        //     } else if(currentTimeStep >= unsignedToInt(elementValues[inNets[1]->getInElement()->getId()].size())) {
        //             std::cerr << "Current time step " << currentTimeStep << " is out of bounds for element values size " << elementValues[inNets[1]->getInElement()->getId()].size() << std::endl;
        //             return Logic::logicX;
        // } else if(inNets[1]->getInElement()->getId() >= elementValues.size()) {
        //     std::cerr << "Input net 1 inElement ID " << inNets[1]->getInElement()->getId() << " is out of bounds for element values size " << elementValues.size() << std::endl;
        //     return Logic::logicX;
        // }
        in1 = elementValues[inNets[1]->getInElement()->getId()][currentTimeStep];
    }
    
    // std::cout << "Simulating AND gate: " << ele.getName() << ", in0=" << in0 << ", in1=" << in1 << std::endl;
    // Simulate the gate
    if (in0 == Logic::logic0 || in1 == Logic::logic0) return Logic::logic0;
    else if(in0 == Logic::logic1 && in1 == Logic::logic1) return Logic::logic1;
    else return Logic::logicX;
}

Logic simulateOR(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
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
    
    // std::cout << "Simulating OR gate: " << ele.getName() << ", in0=" << in0 << ", in1=" << in1 << std::endl;
    // Simulate the gate
    if (in0 == Logic::logic1 || in1 == Logic::logic1) return Logic::logic1;
    else if(in0 == Logic::logicX || in1 == Logic::logicX) return Logic::logicX;
    else return Logic::logic0;
}

Logic simulateNOT(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    // Get the input value
    Logic in0 = Logic::logicX;
    const auto& inNets = ele.getInNets();
    if(inNets[0]->getName().substr(1, 1) == "0") {
        in0 = inputData[currentTimeStep][inNets[0]->getName().back() - '1'];
    } else {
        in0 = elementValues[inNets[0]->getInElement()->getId()][currentTimeStep];
    }
    
    // std::cout << "Simulating NOT gate: " << ele.getName() << ", in0=" << in0 << std::endl;

    // Simulate the gate
    if(in0 == Logic::logic1) return Logic::logic0;
    else if(in0 == Logic::logic0) return Logic::logic1;
    else return Logic::logicX;
}

Logic simulateDFF(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    // Get the input value
    Logic in0 = Logic::logicX;
    const auto& inNets = ele.getInNets();
    if(inNets[1]->getName().substr(1, 1) == "0") {
        in0 = inputData[currentTimeStep][inNets[1]->getName().back() - '1'];
    } else {
        in0 = elementValues[inNets[1]->getInElement()->getId()][currentTimeStep];
    }
    
    // std::cout << "Simulating DFF: " << ele.getName() << ", in0=" << in0 << std::endl;
    return in0;
}


void simulateElement(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    ElementType type = ele.getElementInfo()->getType();
    switch (type) {
        case ElementType::And:
            elementValues[ele.getId()][currentTimeStep] = simulateAND(ele, currentTimeStep, inputData, elementValues);
            break;

        case ElementType::Or:
            elementValues[ele.getId()][currentTimeStep] = simulateOR(ele, currentTimeStep, inputData, elementValues);
            break;
        
        case ElementType::Not:
            elementValues[ele.getId()][currentTimeStep] = simulateNOT(ele, currentTimeStep, inputData, elementValues);
            break;
        
        case ElementType::Dff:
            if(currentTimeStep < unsignedToInt(inputData.size()) - 1) {
                elementValues[ele.getId()][currentTimeStep + 1] =   simulateDFF(ele, currentTimeStep, inputData, elementValues);
            }
            break;

        default:
            std::cerr << "Unknown element type: " << type << std::endl;
            break;
    }
}

std::queue<const Element*> getPreviousElements(const Element* element, std::queue<const Element*> currentQueue, std::vector<const Element*> *elementList) {
    std::queue<const Element*> previousElements;
    std::queue<const Element*> tempQueue = currentQueue;
    for (const Net* inNet : element->getInNets()) {
        bool found = false;
        if (inNet->getInElement() != nullptr) {
            
            while(!tempQueue.empty()) {
                if(inNet->getInElement() == tempQueue.front()) {
                    found = true;
                    // break;
                }
                tempQueue.pop();
            }
            tempQueue = currentQueue;

            for (int i = 0; i < unsignedToInt(elementList->size()); i++) {
                if (elementList->at(i) != nullptr && inNet->getInElement() == elementList->at(i)) {
                    found = true;
                    // break;
                }
            }

            if (!found) {
                if (inNet->getInElement() != nullptr) {
                    previousElements.push(inNet->getInElement());
                    // std::cout << "pushed " << previousElements.back()->getName() << std::endl;
                }
            }
        }
    }
    return previousElements;
}

void reIndexElements(const Circuit* circuit, std::vector<const Element*> *elementList, std::vector<const Net*> *outNetList) {
    std::vector<const Net*> outputNets = std::vector<const Net*>(5, nullptr);
    // const Net* outputNet = nullptr;

    int i = 0;
    // std::cout << "Reindexing elements..." << std::endl;
    // for (auto riter = circuit->getAllNets().rbegin(); riter != circuit->getAllNets().rend(); ++riter) { 
    for (const Net* iter : circuit->getAllNets()) {
        // std::cout << "Checking net " << (*riter)->getName() << " with ID " << (*riter)->getId() << std::endl;
        if(iter->getOutElements()[0] == nullptr) {
            // std::cout << "Found output net: " << riter[0]->getName() << std::endl;
            outputNets[i] = iter;
            outNetList->at(i) = iter;
            i++;
        }
        // std::cout << "done" << std::endl;
    }
    // std::cout << "Output net found: " << std::endl;
    // std::cout << outputNet << std::endl;


    std::queue<const Element*> elementQueue;
    for (const Net* outputNet : outputNets) {
        if (outputNet != nullptr) {
            if (outputNet->getInElement() != nullptr) {
                elementQueue.push(outputNet->getInElement());
            }
        }
    }

    for (int j = 0; j < unsignedToInt(circuit->getAllElements().size()); j++) {
        if (elementQueue.empty()) break; // Prevent crash if queue becomes empty
        // std::cout << "Processing element with ID " << elementQueue.front()->getId() << " and name " << elementQueue.front()->getName() << std::endl;
        std::queue<const Element*> tempElementQueue;
        tempElementQueue = getPreviousElements(elementQueue.front(), elementQueue, elementList);
        elementList->at(unsignedToInt(circuit->getAllElements().size()) - 1 - j) = elementQueue.front();
        elementQueue.pop();
        while (!tempElementQueue.empty()) {
            elementQueue.push(tempElementQueue.front());
            tempElementQueue.pop();
        }
    }
}

bool checkInputs(std::vector<std::vector<Logic>>& elementValues, const Element* element, int32_t currentTimeStep) {
    for (const Net* inNet : element->getInNets()) {
        if(inNet->getName().substr(1, 1) == "0" || inNet->getName() == "CLOCK") {
            continue;
        } else {
            // std::cout << "Checking input net " << inNet->getName() << " at time step " << currentTimeStep << std::endl;
            if (elementValues[inNet->getInElement()->getId()][currentTimeStep] == Logic::logicX) {
                return false;
            }
        }
    }
    return true;
}

void AnalysisEDA::run() {
    //std::cout << __PRETTY_FUNCTION__ << " is not implemented!" << std::endl;

    // Todo: Implement the simulator here
    std::unordered_map<const Element*, Logic> elementValuesOld;
    
    std::vector<std::vector<Logic>> elementValues(unsignedToInt(circuit->getAllElements().back()->getId()) + 1, std::vector<Logic>(unsignedToInt(inputData.size()), Logic::logicX));

    // std::vector<const Element*> elementList = circuit->getAllElements();
    std::vector<const Element*> elementList = std::vector<const Element*>(unsignedToInt(circuit->getAllElements().size()), nullptr);

    // std::vector<std::vector<const Element*>> elementList(unsignedToInt(circuit->getAllElements().size()));
    
    std::vector<const Net*> outNetList = std::vector<const Net*>(5, nullptr);

    reIndexElements(circuit, &elementList, &outNetList);

    // for (const Element* element : elementList) {
    //     std::cout << "Element ID: " << element->getId() << ", name: " << element->getName() << std::endl;
    // }



    for(int currentTimeStep = 0; currentTimeStep < unsignedToInt(inputData.size()); currentTimeStep++) {
        // printValueArray(elementValues);
        int i = 0;
        std::queue<const Element*> elementQueue;
        std::vector<bool> elementSimulated(elementList.size(), false);

        for (int j = 0; j < 5; j++) {
            for (const Element* element : elementList) {
                elementQueue.push(element);
                // std::cout << "Simulating element " << i << ": " << element->getName() << " at time step " << currentTimeStep << std::endl;
                if (checkInputs(elementValues, element, currentTimeStep)) {
                    simulateElement(*element, currentTimeStep, inputData, elementValues);
                    elementSimulated[unsignedToInt(element->getId())] = true;
                } else {
                    // std::cout << "Skipped element " << element->getName() << " at time step " << currentTimeStep << std::endl;
                }
                i++;
            }
        }
        for (const Element* element : elementList) {
            simulateElement(*element, currentTimeStep, inputData, elementValues);
            elementSimulated[unsignedToInt(element->getId())] = true; 
        }
        for (const Net* outNet : outNetList) {
            // std::cout << "Output net " << outNet->getName() << std::endl;
            if (outNet != nullptr) {
                // std::cout << "Output net " << outNet << " at time step " << currentTimeStep << ": ";
                std::cout << /*outNet->getName() << ", " <<*/ elementValues[outNet->getInElement()->getId()][currentTimeStep] << ";";
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl << std::endl;
    // printValueArray(elementValues);

}