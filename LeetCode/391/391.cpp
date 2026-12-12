#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool isRectangleCover(vector<vector<int>>& rectangles) {
        map<pair<int,int>, int> vertices;
        long long area = 0;
        int minX = INT_MAX, minY = INT_MAX, maxX = INT_MIN, maxY = INT_MIN;
        for (auto &r : rectangles) {
            minX = min(minX, r[0]); minY = min(minY, r[1]);
            maxX = max(maxX, r[2]); maxY = max(maxY, r[3]);
            area += 1LL * (r[2]-r[0]) * (r[3]-r[1]);
            pair<int,int> p[4] = {{r[0],r[1]},{r[2],r[1]},
                                  {r[2],r[3]},{r[0],r[3]}};
            for (auto &v : p) vertices[v]++;
        }
        if (area != 1LL*(maxX-minX)*(maxY-minY)) return false;
        int corners = 0;
        for (auto &v : vertices)
            if (v.second % 2) {
                if (v.first.first != minX && v.first.first != maxX ||
                    v.first.second != minY && v.first.second != maxY) return false;
                ++corners;
            }
        return corners == 4;
    }
    bool isRectangleCoverSweep(vector<vector<int>>& rectangles) {
        if (rectangles.empty()) return false;
        vector<int> xs;
        long long area=0;
        int minX=rectangles[0][0],minY=rectangles[0][1];
        int maxX=rectangles[0][2],maxY=rectangles[0][3];
        for (auto &r : rectangles) {
            xs.push_back(r[0]); xs.push_back(r[2]);
            area += 1LL*(r[2]-r[0])*(r[3]-r[1]);
            minX=min(minX,r[0]); minY=min(minY,r[1]);
            maxX=max(maxX,r[2]); maxY=max(maxY,r[3]);
        }
        if (area != 1LL*(maxX-minX)*(maxY-minY)) return false;
        sort(xs.begin(),xs.end()); xs.erase(unique(xs.begin(),xs.end()),xs.end());
        for (int i=0;i+1<(int)xs.size();++i) {
            vector<pair<int,int>> ys;
            for (auto &r : rectangles)
                if (r[0] <= xs[i] && r[2] >= xs[i+1])
                    ys.push_back({r[1],r[3]});
            sort(ys.begin(),ys.end());
            int covered=0, end=minY;
            for (auto &p:ys) {
                if (p.first> end) return false;
                end=max(end,p.second);
                covered=max(covered,end);
            }
            if (covered != maxY) return false;
        }
        return true;
    }
};
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    Solution s;
    vector<vector<vector<int>>> tests = {
        {{1,1,3,3},{3,1,4,2},{3,2,4,4},{1,3,2,4},{2,3,3,4}},
        {{1,1,3,3},{3,1,4,2},{3,2,4,4},{1,3,2,4},{2,3,3,4},{0,0,1,1}},
        {{1,1,2,3},{1,3,2,4},{3,1,4,2},{3,2,4,4},{2,1,3,2},{2,2,3,3}}
    };
    cout << "Problem 391 - Perfect Rectangle\n";
    for (int i=0;i<(int)tests.size();++i) {
        bool a=s.isRectangleCover(tests[i]), b=s.isRectangleCoverSweep(tests[i]);
        cout << "Case " << i+1 << ": vertex=" << a << ", sweep=" << b
             << ", match=" << (a==b ? "yes" : "NO") << '\n';
    }
}