#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    vector<int> queryBruteForce(vector<string> words, const vector<pair<string, string>>& queries) {
        vector<int> answer;
        for (const auto& [prefix, suffix] : queries) {
            int best = -1;
            for (int i = 0; i < static_cast<int>(words.size()); ++i) {
                const string& word = words[i];
                if (word.compare(0, prefix.size(), prefix) == 0 &&
                    word.size() >= suffix.size() &&
                    word.compare(word.size() - suffix.size(), suffix.size(), suffix) == 0)
                    best = i;
            }
            answer.push_back(best);
        }
        return answer;
    }
    vector<int> queryIndexed(vector<string> words, const vector<pair<string, string>>& queries) {
        unordered_map<string, int> bestIndex;
        for (int i = 0; i < static_cast<int>(words.size()); ++i) {
            const string& word = words[i];
            for (int p = 0; p <= static_cast<int>(word.size()); ++p)
                for (int s = 0; s <= static_cast<int>(word.size()); ++s)
                    bestIndex[word.substr(0, p) + "#" + word.substr(word.size() - s)] = i;
        }
        vector<int> answer;
        for (const auto& [prefix, suffix] : queries) {
            auto it = bestIndex.find(prefix + "#" + suffix);
            answer.push_back(it == bestIndex.end() ? -1 : it->second);
        }
        return answer;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    struct Test { vector<string> words; vector<pair<string, string>> queries; };
    vector<Test> tests = {
        {{"apple"}, {{"a", "e"}, {"b", ""}, {"", "e"}}},
        {{"abbb", "ba", "aa"}, {{"a", "a"}, {"", "a"}, {"ab", "bb"}}},
        {{"test", "testing", "best"}, {{"te", "ing"}, {"b", "st"}}}
    };
    Solution solution;
    for (auto test : tests) {
        auto a = solution.queryBruteForce(test.words, test.queries);
        auto b = solution.queryIndexed(test.words, test.queries);
        cout << "Brute force: ";
        for (int x : a) cout << x << ' ';
        cout << "| Indexed: ";
        for (int x : b) cout << x << ' ';
        cout << '\n';
    }
    return 0;
}