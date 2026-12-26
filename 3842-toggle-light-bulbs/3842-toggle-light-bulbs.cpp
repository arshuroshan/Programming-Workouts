class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        array<uint8_t, 101> state{}; // 0 = off, 1 = on
        for (int bulb : bulbs) {
            state[bulb] ^= 1;
        }

        vector<int> result;
        for (int i = 1; i <= 100; ++i) {
            if (state[i]) {
                result.push_back(i);
            }
        }
        return result;
    }
};