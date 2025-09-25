#include <SFML/Window.hpp>
#include <iostream>
#include <vector>
#include <map>
#include <functional>

class Input {
public:
    Input(const Input &) = delete;
    Input &operator=(const Input &) = delete;

    static Input &getInstance() {
        static Input instance;
        return instance;
    }

    ~Input() = default;

    void addKeyFunction(const std::vector<sf::Keyboard::Key> &keys, const std::vector<std::function<void()>> &functions) {
        keyFunctionTable.push_back(std::make_pair(keys, functions));
    }

    void keyPressed(const sf::Keyboard::Key &key) {
        int i = 0;
        for (auto &keyFunctionPair : keyFunctionTable) {
            for (auto &k : keyFunctionPair.first) {
                if (k == key) {
                    printf("UIID: %d\n", i);
                    for (auto &f : keyFunctionPair.second) {
                        f();
                    }
                    return;
                }
            }
            i++;
        }
    }

private:
    Input() = default;

    using KeyList = std::vector<sf::Keyboard::Key>;
    using FunctionList = std::vector<std::function<void()>>;

    std::vector<std::pair<KeyList, FunctionList>> keyFunctionTable;
};
