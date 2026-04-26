#include <iostream>
#include <string>
#include <cctype>

bool isPalindrome(std::string s1) {
	std::string s2 = s1;
	std::reverse(s2.begin(), s2.end());
	return s1 == s2;
}

void fillArr(std::string* arr, std::string line, size_t k) {
	size_t position{};
	size_t wordEnd{};
	int i{};
		while (position != std::string::npos && i < k) {
			position = line.find_first_not_of(' ', position);
			if (position == std::string::npos) { break; }
			wordEnd = line.find(' ', position);
			if (isPalindrome(line.substr(position, wordEnd - position)) && (line.substr(position, wordEnd - position)).size() != 1) {
				arr[i++] = line.substr(position, wordEnd - position);
			}
			position = wordEnd;
		}
}

void sortArr(std::string* arr, size_t k) {
	for (int i = 0; i < k - 1; ++i) {
		for (int j = 0; j < k - i - 1; ++j) {
			if (arr[j] > arr[j + 1]) {
				std::swap(arr[j], arr[j + 1]);
			}
		}
	}
}

void replacePals(std::string* arr, std::string& line, size_t k) {
	size_t position{};
	size_t wordEnd{};
	int i{};
	while (position != std::string::npos && i < k) {
		position = line.find_first_not_of(' ', position);
		if (position == std::string::npos) { break; }
		wordEnd = line.find(' ', position);
		if (isPalindrome(line.substr(position, wordEnd - position)) && (line.substr(position, wordEnd - position)).size() != 1) {
			line.replace(position, wordEnd - position, arr[i]);
			wordEnd = wordEnd - ((line.substr(position, wordEnd - position).size()) - arr[i++].size());
		}
		position = wordEnd;
	}
}

int main()
{
	std::string line;
	std::getline(std::cin, line);
	line += " ";
	int k{};
	std::cin >> k;
	std::string* arr = new std::string[k];
	fillArr(arr, line, k);
	for (int i = 0; i < k; ++i) {
		std::cout << arr[i] << " ";
	}
	std::cout << '\n';
	sortArr(arr, k);
	for (int i = 0; i < k; ++i) {
		std::cout << arr[i] << " ";
	}
	replacePals(arr, line, k);
	std::cout << '\n' << line;
}

