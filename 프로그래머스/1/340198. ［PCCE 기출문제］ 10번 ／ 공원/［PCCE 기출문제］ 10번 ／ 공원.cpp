#include <string>
#include <vector>
#include <iostream>

using namespace std;

bool is_place(int n, const vector<vector<string>>& park) {
    int h = park.size(), w = park[0].size();
    if (n > park.size() || n > park[0].size()) return false;
    for (int i = 0; i < h - n + 1; ++i) {
        for (int j = 0; j < w - n + 1; ++j) {
            bool flag = true;
            for (int r = i; r < i + n; ++r) {
                for (int c = j; c < j + n; ++c) {
                    if (park[r][c] != "-1") flag = false;
                }
            }
            if (flag) return true;
        }
    }
    return false;
}

int solution(vector<int> mats, vector<vector<string>> park) {
    int answer = -1;
    for (auto n : mats) {
        if (is_place(n, park)) answer = max(answer, n);
    }
    return answer;
}