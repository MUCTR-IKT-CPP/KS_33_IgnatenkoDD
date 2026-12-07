
#include <iostream>
#include <map>
#include <vector>
#include <algorithm>
#include <random>
#include <iterator>

using namespace std;

const int N = 5;
const int VECTOR_SIZE = 5;
const int MIN_NUMBER = 1;
const int MAX_NUMBER = 100;
const int MIN_SPECIAL = 80;
const int MAX_SPECIAL = 100;
const int SEARCH_KEY = 3;

template<typename Key, typename Value>
void printMap(const map<Key, vector<Value>>& data){
    for_each(data.begin(), data.end(), [](const auto& pair){
        cout << pair.first << ": [";

        bool first = true;

        for_each(pair.second.begin(), pair.second.end(),
            [&first](const auto& value){
                if(!first){
                    cout << ", ";
                }

                cout << value;
                first = false;
            }
        );

        cout << "]" << endl;
    });
}

template<typename T>
void printVector(const vector<T>& data){
    cout << "[";

    bool first = true;

    for_each(data.begin(), data.end(), [&first](const T& value){
        if(!first){
            cout << ", ";
        }

        cout << value;
        first = false;
    });

    cout << "]" << endl;
}

int main(){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> dist(MIN_NUMBER, MAX_NUMBER);

    map<int, vector<int>> numbers_map;

    for(int i = 1; i <= N; i++){
        vector<int> numbers;

        for(int j = 0; j < VECTOR_SIZE; j++){
            numbers.push_back(dist(gen));
        }

        numbers_map[i] = numbers;
    }

    cout << "Исходная map:" << endl;
    printMap(numbers_map);
    for_each(numbers_map.begin(), numbers_map.end(),
        [](auto& pair){
            sort(pair.second.begin(), pair.second.end());
        }
    );

    cout << "\nMap после сортировки:" << endl;
    printMap(numbers_map);

    auto map_it = numbers_map.find(SEARCH_KEY);

    if(map_it != numbers_map.end()){
        cout << "\nНайден ключ: " << SEARCH_KEY << endl;
        cout << "Вектор: ";
        printVector(map_it->second);

        auto number_it = find_if(
            map_it->second.begin(),
            map_it->second.end(),
            [](int value){
                return value % 7 == 0;
            }
        );

        if(number_it != map_it->second.end()){
            cout << "Первое число, кратное 7: "
                 << *number_it << endl;
        }else{
            cout << "Чисел, кратных 7, нет." << endl;
        }
    }else{
        cout << "\nКлюч не найден." << endl;
    }

    vector<int> special_numbers;

    auto collect_special = [&special_numbers](const auto& pair){
        for_each(pair.second.begin(), pair.second.end(),
            [&special_numbers](int value){
                if(value >= MIN_SPECIAL && value <= MAX_SPECIAL){
                    special_numbers.push_back(value);
                }
            }
        );
    };

    for_each(
        numbers_map.begin(),
        numbers_map.end(),
        collect_special
    );

    cout << "\nОсобые числа от 80 до 100:" << endl;
    printVector(special_numbers);

    cout << "\nПовторный вывод map шаблонной функцией:"
         << endl;

    printMap(numbers_map);

    return 0;
}
