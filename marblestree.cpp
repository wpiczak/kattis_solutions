#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int box_count;
    std::cin >> box_count;

    while (box_count != 0) {
        std::vector<int> load_factor(box_count);
        std::vector<int> child_count(box_count);
        std::vector parent(box_count, -1);

        std::queue<int> leaves;

        for (int i = 0; i < box_count; ++i) {
            int index;
            std::cin >> index;
            --index;

            std::cin >> load_factor[index];
            --load_factor[index];

            std::cin >> child_count[index];

            if (child_count[index] == 0) leaves.push(index);

            for (int j = 0; j < child_count[index]; ++j) {
                int child_index;
                std::cin >> child_index;
                --child_index;

                parent[child_index] = index;
            }
        }

        int result = 0;
        int index = leaves.front();
        while (parent[index] != -1) {
            load_factor[parent[index]] += load_factor[index];
            result += std::abs(load_factor[index]);

            --child_count[parent[index]];

            if (child_count[parent[index]] == 0)
                leaves.push(parent[index]);

            leaves.pop();
            index = leaves.front();
        }

        std::cout << result << '\n';

        std::cin >> box_count;
    }

    return 0;
}
