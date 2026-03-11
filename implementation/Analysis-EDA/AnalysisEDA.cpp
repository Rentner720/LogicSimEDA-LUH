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
    // This function is primarily for debugging, printing the all values of the elements at each time step to the console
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
    // Helper function to convert unsigned long int to int
    const int Int = static_cast<int>(unsignedInt);
    return Int;
}


Logic simulateAND(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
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
    
    // return in value
    return in0;
}


void simulateElement(const Element& ele, int32_t currentTimeStep, const std::vector<std::vector<Logic>>& inputData, std::vector<std::vector<Logic>>& elementValues) {
    // This function calls the appropriate function for each type of element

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

        default: // This should never happen, since the parser should only create elements with valid types. But we print an error message just in case.
            std::cerr << "Unknown element type: " << type << std::endl;
            break;
    }
}

std::queue<const Element*> getPreviousElements(const Element* element, std::queue<const Element*> currentQueue, std::vector<const Element*> *elementList) {
    // This function returns a queue of all elements that are directly
    // connected to the input nets of the given element and are
    // not already in the current queue or in the element list

    std::queue<const Element*> previousElements;
    std::queue<const Element*> tempQueue = currentQueue;
    for (const Net* inNet : element->getInNets()) {
        bool found = false; // This is used to make sure the element is not already in the queue or in the element list
        if (inNet->getInElement() != nullptr) {

            // Check if the element is already in the currentQueue
            while(!tempQueue.empty()) {
                if(inNet->getInElement() == tempQueue.front()) {
                    found = true;
                }
                tempQueue.pop();
            }
            tempQueue = currentQueue;

            // Check if the element is already in the elementList
            for (int i = 0; i < unsignedToInt(elementList->size()); i++) {
                if (elementList->at(i) != nullptr && inNet->getInElement() == elementList->at(i)) {
                    found = true;
                }
            }

            // Add the element to the previousElements queue
            if (!found) {
                if (inNet->getInElement() != nullptr) {
                    previousElements.push(inNet->getInElement());
                }
            }
        }
    }
    return previousElements;
}

void reIndexElements(const Circuit* circuit, std::vector<const Element*> *elementList, std::vector<const Net*> *outNetList) {
    // This function is used to reindex the elements, since the normal indexing
    // sometimes breaks the simulation because of the order of the elements.

    // Get the output nets which are the output signals
    std::vector<const Net*> outputNets = std::vector<const Net*>(5, nullptr);
    int i = 0;
    for (const Net* iter : circuit->getAllNets()) {
        if(iter->getOutElements()[0] == nullptr) {
            outputNets[i] = iter;
            outNetList->at(i) = iter;
            i++;
        }
    }
    
    // Add the last elements before the output nets to the element list, making them
    // the last elements to be simulated, since they are the output signals
    std::queue<const Element*> elementQueue;
    for (const Net* outputNet : outputNets) {
        if (outputNet != nullptr) {
            if (outputNet->getInElement() != nullptr) {
                elementQueue.push(outputNet->getInElement());
            }
        }
    }

    // Using width first search to add the elements to the element list, starting from
    // the output nets and going backwards through the circuit.
    // This way we make sure that the elements are added in the correct order for the simulation.
    for (int j = 0; j < unsignedToInt(circuit->getAllElements().size()); j++) {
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
    // This function checks if all input values have already been simulated,
    // which is necessary to simulate the current element.
    // It returns true if all input values are available and false otherwise.

    for (const Net* inNet : element->getInNets()) {
        // Skipping all primary inputs and clocks
        if(inNet->getName().substr(1, 1) == "0" || inNet->getName() == "CLOCK") {
            continue;
        }
        // If any input value is not available yet, return false
        else {
            if (elementValues[inNet->getInElement()->getId()][currentTimeStep] == Logic::logicX) {
                return false;
            }
        }
    }
    return true;
}

void AnalysisEDA::run() {

    // Double "array" of logic values for all elements at each time step, initialized to logicX
    std::vector<std::vector<Logic>> elementValues(unsignedToInt(circuit->getAllElements().back()->getId()) + 1, std::vector<Logic>(unsignedToInt(inputData.size()), Logic::logicX));
    
    // Element list with the same elements but in the order they should be simulated, which is determined by the reIndexElements function (initially all elements are nullptr)
    std::vector<const Element*> elementList = std::vector<const Element*>(unsignedToInt(circuit->getAllElements().size()), nullptr);

    // List of the Output nets, which are the output signals, initialized to nullptr
    std::vector<const Net*> outNetList = std::vector<const Net*>(5, nullptr);

    // Reindexing the elements and getting the output nets
    reIndexElements(circuit, &elementList, &outNetList);

    // Simulating the circuit for each time step
    for(int currentTimeStep = 0; currentTimeStep < unsignedToInt(inputData.size()); currentTimeStep++) {
        // printValueArray(elementValues);

        // Queue for the elements to be simulated, initialized with all elements
        // in the order determined by the reIndexElements function,
        // which should be the correct order for the simulation
        std::queue<const Element*> elementQueue;

        // Vector to keep track, which elements have already been simulated in the current time step
        std::vector<bool> elementSimulated(elementList.size(), false);

        // Looping twice through the element list, since for some circuits it is difficult to determine the correct order of the elements for the simulation (this is only needed to be twice for RCA)
        for (int j = 0; j < 2; j++) {
            for (const Element* element : elementList) {
                elementQueue.push(element);

                // check if element inputs are ready
                if (checkInputs(elementValues, element, currentTimeStep)) {
                    simulateElement(*element, currentTimeStep, inputData, elementValues);
                    elementSimulated[unsignedToInt(element->getId())] = true;
                }
            }
        }

        // Simulate remaining elements, which were not simulated in the first two loops,
        // since their inputs were not ready yet
        for (const Element* element : elementList) {
            simulateElement(*element, currentTimeStep, inputData, elementValues);
            elementSimulated[unsignedToInt(element->getId())] = true; 
        }

        // Print the output values for the current time step
        for (const Net* outNet : outNetList) {
            if (outNet != nullptr) {
                std::cout << elementValues[outNet->getInElement()->getId()][currentTimeStep] << ";";
            }
        }
        std::cout << std::endl;
    }
    std::cout << std::endl;
    // printValueArray(elementValues);

}