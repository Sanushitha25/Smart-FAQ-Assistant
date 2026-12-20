#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>
#include <cctype>
using namespace std;

struct FAQ { string question, answer; };

// Smallest number of letter edits that turns a into b (typo check)
int editDistance(const string &a, const string &b) {
    vector<int> d(b.size() + 1);
    for (size_t j = 0; j <= b.size(); j++) d[j] = j;
    for (size_t i = 1; i <= a.size(); i++) {
        int prev = d[0];
        d[0] = i;
        for (size_t j = 1; j <= b.size(); j++) {
            int old = d[j];
            d[j] = min({d[j] + 1, d[j-1] + 1, prev + (a[i-1] != b[j-1])});
            prev = old;
        }
    }
    return d[b.size()];
}

// Lowercase, remove punctuation and common words, map synonyms
set<string> keywords(string text) {
    static const set<string> stop = {"a","an","the","is","are","i","to","of","for",
        "what","how","when","where","can","do","does","my","in","on","me"};
    static const map<string,string> syn = {{"fees","fee"},{"cost","fee"},
        {"timing","time"},{"timings","time"},{"hours","time"},
        {"exams","exam"},{"test","exam"},{"books","library"}};
    for (char &c : text)
        c = isalnum((unsigned char)c) ? tolower((unsigned char)c) : ' ';
    istringstream in(text);
    set<string> result;
    string w;
    while (in >> w) {
        if (stop.count(w)) continue;
        result.insert(syn.count(w) ? syn.at(w) : w);
    }
    return result;
}

// Share of matching keywords, from 0 to 1
double score(const set<string> &user, const set<string> &faq) {
    if (user.empty() || faq.empty()) return 0;
    int hits = 0;
    for (const string &u : user)
        for (const string &f : faq)
            if (u == f || (u.size() > 3 && editDistance(u, f) == 1)) { hits++; break; }
    return min(1.0, 2.0 * hits / (user.size() + faq.size()));
}

int main() {
    vector<FAQ> faqs = {
        {"What is the college time?", "College runs from 9 AM to 4 PM."},
        {"How to pay the fee?", "Pay the fee online or at the office counter."},
        {"When is the exam?", "Exam dates are posted on the notice board."},
        {"Where is the library?", "The library is on the first floor."},
        {"How to apply for leave?", "Submit a leave letter to your class advisor."}};
    cout << "===== SMART FAQ ASSISTANT =====\nType 'exit' to quit.\n";
    string input;
    while (true) {
        cout << "\nYou: ";
        if (!getline(cin, input) || input == "exit") break;
        set<string> user = keywords(input);
        double best = 0;
        int index = -1;
        for (size_t i = 0; i < faqs.size(); i++) {
            double s = score(user, keywords(faqs[i].question));
            if (s > best) { best = s; index = i; }
        }
        if (best >= 0.5)
            cout << "Bot: " << faqs[index].answer
                 << "  [match " << int(best * 100) << "%]\n";
        else {
            if (best >= 0.25)
                cout << "Bot: Did you mean: " << faqs[index].question << "\n";
            else
                cout << "Bot: Sorry, I do not know that yet.\n";
            ofstream("unanswered.txt", ios::app) << input << "\n";
        }
    }
    cout << "Bot: Thank you!\n";
}
