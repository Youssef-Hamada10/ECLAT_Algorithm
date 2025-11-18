#include <iostream>
#include <map>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <set>
#include <algorithm>
#include <iterator>
#include <iomanip>

using namespace std;

int min_support = 3;
double min_confidence = 0.8;
int total_transactions;

map<int, vector<char>> readData(string fileName);
map<set<char>, set<int>> allFreqItemSets;
set<char> mergeSets(set<char> set1, set<char> set2);
bool check_merge(set<char> set1, set<char> set2);
void eliminateNonFreq(map<set<char>, set<int>>& freqItemSets);
void displayFrequentItemSets(map<set<char>, set<int>>& freqItemSets);
vector<set<char>> generateSubsets(const set<char>& itemset);
void addFreqItemsets(map<set<char>, set<int>>& freqItemSets);
void generateAssociationRules();
void eclat(map<int, vector<char>>hTable);

int main()
{
    cout << "Enter the minimum support count : ";
    cin >> min_support;
    cout << "Enter the minimum confidence : ";
    cin >> min_confidence;
    cout << "================================================================\n";
    // Read Horizontal Data
    map<int, vector<char>> hTable = readData("data");
    // Passing Horizonatl Table To ECLAT Algorithm
    eclat(hTable);
    return 0;
}

map<int, vector<char>> readData(string fileName) {
    map<int, vector<char>>hTable;
    int TID;
    vector<char>TItems;
    ifstream file(fileName + ".csv");
    if (!file) {
        cout << "Error opening file!" << endl;
    }
    string line, item;
    getline(file, line); // ignore header

    while (getline(file, line)) {
        item.clear();
        TItems.clear();
        TID = stoi(line.substr(0, line.find(',')));
        line = line.substr(line.find(',') + 2, line.size());
        stringstream items(line);
        while (getline(items, item, ',')) {
            TItems.push_back(item[0]);
        }
        hTable.insert({ TID, TItems });
    }
    return hTable;
}

bool check_merge(set<char> set1, set<char> set2) {
    auto it1 = set1.begin();
    auto it2 = set2.begin();
    auto lastOne1 = prev(set1.end());
    auto lastOne2 = prev(set2.end());

    while (it1 != lastOne1 && it2 != lastOne2) {
        if (*it1 != *it2) {
            return false;
        }
        ++it1, ++it2;
    }
    return true;
};

set<char> mergeSets(set<char> set1, set<char> set2) {
    set<char> result;
    for (auto it = set1.begin(); it != set1.end(); it++) {
        result.insert(*it);
    }
    result.insert(*set2.rbegin());
    return result;
}

void eliminateNonFreq(map<set<char>, set<int>>& freqItemSets) {
    for (auto it = freqItemSets.begin(); it != freqItemSets.end();) {
        auto ite = it;
        ++it;
        if (ite->second.size() < min_support) {
            freqItemSets.erase(ite);
        }
    }
}

vector<set<char>> generateSubsets(const set<char>& itemset) {
    vector<char> items(itemset.begin(), itemset.end());
    vector<set<char>> subsets;
    for (int mask = 1; mask < (1 << items.size()) - 1; mask++) {
        set<char> subset;
        for (int i = 0; i < items.size(); i++)
            if (mask & (1 << i))
                subset.insert(items[i]);
        subsets.push_back(subset);
    }
    return subsets;
}

void displayFrequentItemSets(map<set<char>, set<int>>& freqItemSets) {
    if (freqItemSets.empty()) {
        return;
    }
    cout << freqItemSets.begin()->first.size() << " - Frequent Item Sets:\n";
    cout << "-------------------------\n";
    for (auto it = freqItemSets.begin(); it != freqItemSets.end(); it++) {
        cout << "Keys: " << " \t";
        for (auto ite = it->first.begin(); ite != it->first.end(); ite++) {
            cout << *ite << " ";
        }
        cout << "\t";
        for (auto iti = it->second.begin(); iti != it->second.end(); iti++) {
            cout << *iti << "  ";
        }
        cout << "\n";
    }
    cout << "======================================================\n";
};

void addFreqItemsets(map<set<char>, set<int>>& freqItemSets) {
    for (auto it = freqItemSets.begin(); it != freqItemSets.end(); it++) {
        allFreqItemSets.insert(*it);
    }
}

void generateAssociationRules() {
    cout << "\n==================================== ASSOCIATION RULES ===========================================\n";

    for (auto& freqItemset : allFreqItemSets) {
        // Set Of Keys Of All Frequent Itemsets
        const set<char>& itemsetKeys = freqItemset.first;
        // Support Of Each Frequent Itemset
        int itemsetSupportCount = freqItemset.second.size();
        double itemsetSupport = (double)itemsetSupportCount / total_transactions;

        if (itemsetKeys.size() < 2) {
            continue;
        }
        vector<set<char>> subsets = generateSubsets(itemsetKeys);
        for (auto& lhs : subsets) {
            set<char> rhs;
            set_difference(
                itemsetKeys.begin(), itemsetKeys.end(),
                lhs.begin(), lhs.end(),
                inserter(rhs, rhs.begin())
            );
            if (!allFreqItemSets.count(lhs) || !allFreqItemSets.count(rhs)) {
                continue;
            }
            // Calculating Support And Confidence
            double lhsSupport = (double)allFreqItemSets[lhs].size() / total_transactions;
            double rhsSupport = (double)allFreqItemSets[rhs].size() / total_transactions;
            double confidence = lhsSupport == 0 ? 0 : itemsetSupport / lhsSupport;
            double lift = rhsSupport == 0 ? 0 : confidence / rhsSupport;

            cout << left << setw(15) << (confidence >= min_confidence ? "[Strong]" : "[Not Strong]");
            string LHS = "{ ", RHS = "{ ";
            for (auto it = lhs.begin(); it != lhs.end(); it++) {
                LHS += *it;
            }
            
            for (auto it = rhs.begin(); it != rhs.end(); it++) {
                RHS += *it;
            }
            LHS += " }", RHS += " }";
            cout << left << setw(10) << LHS << left << setw(6) << "-->" << left << setw(10) << RHS;
            cout << "| Support = " << itemsetSupport << right << setw(18) << "| Confidence = " << left << setw(11) << confidence << "| Lift = " << lift << "\n";
        }
    }
    cout << "==================================================================================================\n";
}

void generateFreqItemsets(map<set<char>, set<int>>& freqItemSets) {
    map<set<char>, set<int>> reducedFreqItemSets;
    bool isMergeExist = false;
    eliminateNonFreq(freqItemSets);
    addFreqItemsets(freqItemSets);
    displayFrequentItemSets(freqItemSets);

    if (freqItemSets.size() <= 1) {
        eliminateNonFreq(allFreqItemSets);
        return;
    }
    for (auto it = freqItemSets.begin(); it != freqItemSets.end(); it++) {
        auto tempIt = it;
        for (auto ite = ++tempIt; ite != freqItemSets.end(); ite++) {
            if (check_merge(it->first, ite->first)) {
                isMergeExist = true;
                set<char> reducedFreqItemSetsKeys = mergeSets(it->first, ite->first);
                set<int> reducedFreqItemSetsValues;
                set_intersection(
                    it->second.begin(),
                    it->second.end(),
                    ite->second.begin(),
                    ite->second.end(),
                    inserter(reducedFreqItemSetsValues, reducedFreqItemSetsValues.begin())
                );
                allFreqItemSets.insert({ reducedFreqItemSetsKeys, reducedFreqItemSetsValues });
                reducedFreqItemSets.insert({ reducedFreqItemSetsKeys, reducedFreqItemSetsValues });
            }
        }
    }
    if (!isMergeExist) {
        return;
    }
    generateFreqItemsets(reducedFreqItemSets);
}

void eclat(map<int, vector<char>>hTable) {
    // Vertical Data
    map<set<char>, set<int>>vTable;
    // Get The Total Transactions
    total_transactions = hTable.size();
    // translate the horizontal dataset to vertical
    for (auto it = hTable.begin(); it != hTable.end(); it++) {
        for (int i = 0; i < it->second.size(); i++) {
            vTable[{ it->second[i] }].insert(it->first);
        }
    }
    // Display The Vertical Dataset After Transilation
    cout << "Vertical Data Set:\n=====================================\n";
    cout << "Items\tT_IDs\n";
    for (auto it = vTable.begin(); it != vTable.end(); it++) {
        cout << *it->first.begin() << "\t";
        for (auto ite = it->second.begin(); ite != it->second.end(); ite++) {
            cout << *ite << " ";
        }
        cout << "\n";
    }
    cout << "==================================================\n";
    cout << "\nECLAT Algorithm:\n";
    cout << "==================================================\n";
    if (!vTable.begin()->first.size()) {
        return;
    }
    // Generate N-Frequent Itemsets
    generateFreqItemsets(vTable);
    // Generate Association Rules
    generateAssociationRules();
}
