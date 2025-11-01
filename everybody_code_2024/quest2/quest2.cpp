#include <iostream>
#include <fstream>
#include <numeric>
#include <ranges>
#include <vector>
#include <stdexcept>

std::tuple<std::string, std::string> readFileA(std::string filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return {"", ""};
    }

    std::string words;
    std::string temp;
    std::string sentence;
    std::getline(file, words);
    std::getline(file, temp);
    std::getline(file, sentence);
    file.close();

    return {words, sentence};
}

std::tuple<std::string, std::string> readFileB(std::string filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return {"", ""};
    }

    std::string words;
    std::string temp;
    std::string sentence;
    std::getline(file, words);
    std::getline(file, temp);

    while (std::getline(file, temp))
    {
        sentence = sentence + " " + temp;
    }

    file.close();

    return {words, sentence};
}

std::vector<std::string> split(std::string text, std::string sep)
{
    std::vector<std::string> list;
    int start = 0;
    auto end = text.find(sep, start + 1);
    while (start < text.length())
    {
        end = text.find(sep, start + 1);
        if (end == std::string::npos)
            end = text.length();

        list.push_back(text.substr(start, end - start));
        start = end + 1;
    }
    return list;
}

int countMatches(std::string text, std::string toMatch)
{
    int matches = 0;
    int start = 0;
    auto end = 0;
    while (start < text.length())
    {
        end = text.find(toMatch, start);
        if (end == std::string::npos)
            end = text.length();
        else
            matches++;
        start = end + 1;
    }
    std::cout << toMatch << " " << matches << std::endl;
    return matches;
}

int part1()
{
    const auto lines = readFileA("inputA.txt");
    auto words = split(std::get<0>(lines).substr(6), ",");
    auto sentence = std::get<1>(lines);

    auto total = 0;
    for (const auto &word : words)
    {
        total += countMatches(sentence, word);
    }

    std::cout << total << std::endl;
    return 0;
}

int part2()
{
    std::ifstream file("inputB.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return -1;
    }
    std::string wordsLine;
    std::getline(file, wordsLine);
    std::vector<std::string> words = split(wordsLine.substr(6), ",");

    auto wordCount = words.size();
    for (auto i = 0; i < wordCount; i++)
    {
        std::string copy(words[i]);
        std::reverse(copy.begin(), copy.end());
        words.push_back(copy);
    }

    std::string sentence;
    auto total = 0;
    while (std::getline(file, sentence))
    {
        if (sentence != "")
        {
            bool used[sentence.length()];
            for (auto i = 0; i < sentence.length(); i++)
            {
                used[i]=false;
            }

            for (const auto &word : words)
            {
                int start = 0;
                auto next = 0;
                while (start < sentence.length())
                {
                    next = sentence.find(word, start);
                    if (next == std::string::npos)
                        next = sentence.length();
                    else
                    {
                        // Mark next to next + word.length() as seen
                        for (auto i = next; i < (next + word.length()); i++)
                        {
                            used[i] = true;
                        }
                    }
                    start = next + 1;
                }
            }


            for (auto i = 0; i < sentence.length(); i++)
            {
                if (used[i])
                    total++;
            }
        }
    }
    std::cout << " " << total << std::endl;

    return 0;
}

inline int mod(int a, int b) {
    int ret = a % b;
    return ret >= 0 ? ret : ret + b;
}

int part3()
{
    std::ifstream file("inputC.txt");
    if (!file.is_open())
    {
        std::cerr << "Error: Could not open file." << std::endl;
        return -1;
    }
    std::string wordsLine;
    std::getline(file, wordsLine);
    std::vector<std::string> words = split(wordsLine.substr(6), ",");


    std::string sentence;
    std::string temp;
    auto height = 0;
    while (std::getline(file, temp))
    {
        if (temp != "")
        {
            sentence = sentence + temp;
            height++;
        }
    }
    auto width = sentence.length() / height;

    bool used[sentence.length()];
    for (auto i = 0; i < sentence.length(); i++)
    {
        used[i]=false;
    }

    auto total = 0;
    auto up = std::tuple<int,int> {0,1};
    auto down = std::tuple<int,int> {0,-1};
    auto left = std::tuple<int,int> {-1,0};
    auto right = std::tuple<int,int> {1,0};
    std::vector<std::tuple<int,int>> dirs = {up, down, left, right} ;

    for(auto x = 0; x < width; x++)
    {
        for(auto y = 0; y < height; y++)
        {
            for (const auto &word : words)
            {
                for (const auto &dir : dirs)
                {
                    auto xOff = std::get<0>(dir);
                    auto yOff = std::get<1>(dir);

                    bool ok = true;
                    for(auto o = 0; o < word.length(); o++)
                    {
                        auto x2 = mod(x + (o * xOff), width);
                        auto y2 = y + (o * yOff);
                        if (y2 >= 0 && y2 < height)
                        {
                            auto index = x2 + ( y2 * width );
                            if (sentence[index] != word[o])
                            {
                                ok = false;
                                break;
                            }
                        } 
                        else
                        {
                            ok=false;
                            break;
                        }
                    }
                    if (ok)
                    {
                        for(auto o = 0; o < word.length(); o++)
                        {
                            auto x2 = mod(x + (o * xOff), width);
                            auto y2 = y + (o * yOff);
                            auto index = x2 + ( y2 * width );
                            if (!used[index]) 
                            {
                                // std::cout << " " << sentence[index] << " " << word << std::endl;
                                total++;
                                used[index] = true;
                            }
                        }
                    }
                }

            }
        }
    }


    std::cout << " " << total << std::endl;

    return 0;
}


int main()
{
    part3();
}