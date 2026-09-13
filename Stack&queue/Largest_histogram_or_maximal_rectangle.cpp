#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    void display(vector<vector<int>>& hist){
        for(int i=0;i<hist.size();i++){
            for(int j=0;j<hist[0].size();j++){
                cout<<hist[i][j]<<" ";
            }
            cout<<endl;
        }
    }
    int Area(vector<int>& v, int c){
        stack<int> st;
        int maxArea =0;
        for(int i=0;i<c;i++){
            while(!st.empty() && v[i] <= v[st.top()]){ // next smaller element
                int element = st.top(); //height of histogram and current mid element
                st.pop();
                int nse = i; //i is the nse of element
                int pse = -1; // this is the pse of element
                if(!st.empty()){
                    pse = st.top();
                }
                maxArea = max(maxArea, v[element]*(nse-pse-1));
            }
            st.push(i);
        }

        // for remaining things in stack
        while(!st.empty()){
            int nse = c;
            int element = st.top();
            st.pop();
            int pse =-1;
            if(!st.empty()){
                pse = st.top();
            }
            maxArea = max(maxArea, v[element]*(nse-pse-1));
        }


        return maxArea;
    }
public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int r = matrix.size();
        int c = matrix[0].size();

        vector<vector<int>> hist(r,vector<int>(c,0));

        // make histogram using prefix sum
        for(int i=0;i<c;i++){
            int sum =0;
            for(int j =0;j<r;j++){
                if(matrix[j][i] == '1'){
                    sum++;
                }
                else{
                    sum =0;
                }
                hist[j][i] = sum;
            }
        }

        display(hist);
        
        int maxi = 0;
        //now we have to go from row wise
        for(int i=0;i<r;i++){
            maxi = max(maxi , Area(hist[i],c));
        }

        return maxi;
    }
};

int main() {
    Solution sol;

    // Ready-made input
    vector<vector<char>> matrix = {
        {'1','0','1','0','0'},
        {'1','0','1','1','1'},
        {'1','1','1','1','1'},
        {'1','0','0','1','0'}
    };

    int ans = sol.maximalRectangle(matrix);
    cout << "Maximal Rectangle Area = " << ans << endl;

    return 0;
}