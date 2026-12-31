#include <iostream>
#include <string>
#include <sstream>
#include "DynamicList.hpp"
#include "Graph.hpp"

// Input:
//   <node count> <edge count>
//   <node numbers>
//   <u> <v> <cost>        (one line per street)
//
// Commands: test | join <node> | left <node> |
//           update <u> <v> <cost> | close <u> <v> | open <u> <v> |
//           add <u> <v> <cost> | remove <u> <v> |
//           mode fair | mode weighted <a> | exit
//
// Do not print prompt characters.

namespace {
    bool hasExtraTokens(std::istringstream& iss) {
        std::string extra;
        return static_cast<bool>(iss >> extra);
    }
    bool parseOneInt(std::istringstream& iss, int& a) {
        return static_cast<bool>(iss >> a) && !hasExtraTokens(iss);
    }
    bool parseTwoInts(std::istringstream& iss, int& a, int& b) {
        return static_cast<bool>(iss >> a >> b) && !hasExtraTokens(iss);
    }
    bool parseThreeInts(std::istringstream& iss, int& a, int& b, int& c) {
        return static_cast<bool>(iss >> a >> b >> c) && !hasExtraTokens(iss);
    }
    bool readInitialGraph(Graph& graph) {
        std::string line;
        if (!std::getline(std::cin, line)) {std::cerr << "Error: missing initial graph header.\n"; return false;}
        int nodeCount = 0;
        int edgeCount = 0;
        {std::istringstream headerIss(line);
        if (!parseTwoInts(headerIss, nodeCount, edgeCount) || nodeCount < 0 || edgeCount < 0) {
            std::cerr << "Error: invalid node count or edge count.\n";
            return false;
        }}
        if (nodeCount > 0) {
            if (!std::getline(std::cin, line)) {
                std::cerr << "Error: missing cafe numbers line.\n";
                return false;
            }
            std::istringstream nodesIss(line);
            for (int i=0; i<nodeCount; ++i) {
                int number = 0;
                if (!(nodesIss >> number)) {std::cerr << "Error: invalid or incomplete cafe numbers.\n"; return false;}
                if (!graph.addNode(number)) {std::cerr << "Error: duplicate cafe number " << number << ".\n";  return false;}
            }
            if (hasExtraTokens(nodesIss)) {
                std::cerr << "Error: extra tokens on cafe numbers line.\n";
                return false;
            }
        }
        for (int i=0;i< edgeCount; ++i) {
            if (!std::getline(std::cin, line)) {std::cerr << "Error: incomplete street list.\n"; return false;}
            int u =0, v = 0, cost = 0;
            std::istringstream edgeIss(line);
            if (!parseThreeInts(edgeIss, u, v, cost)) {std::cerr << "Error: invalid street format.\n"; return false;}
            if (!graph.addEdge(u, v, cost)) {std::cerr << "Error: invalid or duplicate street (" << u << ", " << v << ").\n"; return false;}
        }
        return true;
    }
}
int main() {
    Graph graph;
    if (!readInitialGraph(graph)) return 1;
    DynamicList<int> participants;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream iss(line);
        std::string command;
        if (!(iss >> command)) continue;
        if (command == "exit") {
            if (hasExtraTokens(iss)) {std::cerr << "Error: exit does not take arguments.\n"; continue;}
            break;
        }
        else if (command == "test") {
            if (hasExtraTokens(iss)) {std::cerr << "Error: test does not take arguments.\n"; continue;}
            graph.printDfsOrder();
        }
        else if (command =="join") {
            int node = 0;
            if (!parseOneInt(iss, node)) {std::cerr << "Error: invalid arguments for join.\n"; continue;}
            if (!graph.hasNode(node)) {std::cerr << "Error: cafe " << node << " does not exist.\n"; continue;}
            participants.pushBack(node);
            graph.printFairMeetingNodes(participants);
        }
        else if (command == "left") {
            int node = 0;
            if (!parseOneInt(iss, node)) {std::cerr << "Error: invalid arguments for left.\n"; continue;}
            bool removed = participants.removeFirstIf([node](int origin) {return origin == node;});
            if (!removed) {std::cerr << "Error: no participant at cafe " << node << ".\n"; continue;}
            graph.printFairMeetingNodes(participants);
        }
        else if (command == "mode") {
            std::string modeName;
            if (!(iss >> modeName)) {
                std::cerr << "Error: missing mode name.\n";
                continue;
            }
            if (modeName == "fair") {
                if (hasExtraTokens(iss)) {std::cerr << "Error: mode fair does not take extra arguments.\n"; continue;}
                graph.setFairMode();
                if (!participants.isEmpty()) {graph.printFairMeetingNodes(participants);}
            }
            else if (modeName == "weighted") {
                double alpha = 0.0;
                if (!(iss >> alpha) || hasExtraTokens(iss)) {std::cerr << "Error: invalid alpha for mode weighted.\n"; continue;}
                if (!graph.setWeightedMode(alpha)) {std::cerr << "Error: alpha must be finite and in [0, 1].\n"; continue;}
                if (!participants.isEmpty())  {graph.printFairMeetingNodes(participants);}
            }
            else {std::cerr << "Error: unknown mode '" << modeName << "'.\n";}
        }
        else if (command == "add") {
            int u=0, v=0, cost=0;
            if (!parseThreeInts(iss, u, v, cost)) {std::cerr << "Error: invalid arguments for add.\n"; continue;}
            if (!graph.addEdge(u, v, cost)) {std::cerr << "Error: cannot add street (" << u << ", " << v << ").\n"; continue;}
            if (!participants.isEmpty()) {graph.printFairMeetingNodes(participants);}
        }
        else if (command == "remove") {
            int u = 0, v = 0;
            if (!parseTwoInts(iss, u, v)) {std::cerr << "Error: invalid arguments for remove.\n"; continue;}
            if (!graph.removeEdge(u, v)) {std::cerr << "Error: cannot remove street (" << u << ", " << v << ").\n"; continue;}
            if (!participants.isEmpty()) {graph.printFairMeetingNodes(participants);}
        }
        else if (command == "update") {
            int u = 0, v= 0, cost = 0;
            if (!parseThreeInts(iss, u, v, cost)) {std::cerr << "Error: invalid arguments for update.\n"; continue;}
            if (!graph.updateEdge(u, v, cost)) {std::cerr << "Error: cannot update street (" << u << ", " << v << ").\n"; continue;}
            if (!participants.isEmpty()) {graph.printFairMeetingNodes(participants);}
        }
        else if (command == "close") {
            int u = 0, v= 0;
            if (!parseTwoInts(iss, u, v)) {std::cerr << "Error: invalid arguments for close.\n"; continue;}
            if (!graph.closeEdge(u, v)) {std::cerr << "Error: cannot close street (" << u << ", " << v << ").\n"; continue;}
            if (!participants.isEmpty()) {graph.printFairMeetingNodes(participants);}
        }
        else if (command == "open") {
            int u = 0, v= 0;
            if (!parseTwoInts(iss, u, v)) {std::cerr << "Error: invalid arguments for open.\n"; continue;}
            if (!graph.openEdge(u, v)) {std::cerr << "Error: cannot open street (" << u << ", " << v << ").\n"; continue;}
            if (!participants.isEmpty()) {graph.printFairMeetingNodes(participants);}
        }
        else {std::cerr << "Error: unknown command '" << command << "'.\n";}
    }
    return 0;
}