#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <cstring>

using namespace std;

#define WORD_LENGTH 20
#define VEC_SIZE 50

vector<vector<string>> input = {
	{"orange", "rubber", "ball"}
};

// What 914 outputted from the above inputs on the various settings
vector<vector<string>> output_1 = {
	{"large", "orange", "rubber", "ball"}
};

vector<vector<string>> output_fine = {
	{"largest", "orange", "rubber", "ball", "antigravity", "anomalous"}
};

vector<vector<string>> output_coarse = {
	{"small", "orange", "rubber", "ball", "dense"}
};

string emb_base_filename = "data/embedding";

int main() {
	// Binary file names from process_emb output
	string words_filename = emb_base_filename + "_words.txt";
	string vecs_filename = emb_base_filename + "_vec.bin";

	// Load all words and build word->index map
	unordered_map<string, int> word_to_index;
	vector<string> index_to_word;

	ifstream words_file(words_filename, ios::binary);
	if (!words_file.is_open()) {
		cerr << "Error opening words file: " << words_filename << endl;
		return 1;
	}

	cout << "Loading words from " << words_filename << " ..." << endl;
	char word_buffer[WORD_LENGTH + 2];
	int index = 0;
	while (words_file.read(word_buffer, WORD_LENGTH + 1)) {
		// Extract word (null-terminated, padded to WORD_LENGTH)
		string word(word_buffer);
		word_to_index[word] = index;
		index_to_word.push_back(word);
		index++;
		if (index % 100000 == 0) {
			cout << "  Loaded " << index << " words..." << endl;
		}
	}
	words_file.close();

	cout << "Loaded " << index << " words into map" << endl;

	// Load all vectors into array
	ifstream vecs_file(vecs_filename, ios::binary);
	if (!vecs_file.is_open()) {
		cerr << "Error opening vectors file: " << vecs_filename << endl;
		return 1;
	}

	// Allocate array for all vectors
	int num_words = index_to_word.size();
	float** embeddings = new float*[num_words];
	for (int i = 0; i < num_words; ++i) {
		embeddings[i] = new float[VEC_SIZE];
		vecs_file.read(reinterpret_cast<char*>(embeddings[i]), sizeof(float) * VEC_SIZE);
	}
	vecs_file.close();

	cout << "Loaded " << num_words << " vectors (" << VEC_SIZE << " dimensions each)" << endl << endl;

	// Test: Look up words from our test data
	vector<string> all_words;
	vector<vector<string>> everything;
	everything.insert(everything.end(), input.begin(), input.end());
	everything.insert(everything.end(), output_1.begin(), output_1.end());
	everything.insert(everything.end(), output_fine.begin(), output_fine.end());
	everything.insert(everything.end(), output_coarse.begin(), output_coarse.end());

	for (const auto& vec : everything) {
		for (const auto& word : vec) {
			if (find(all_words.begin(), all_words.end(), word) == all_words.end()) {
				all_words.push_back(word);
			}
		}
	}

	// Display found words and their vectors
	for (const auto& word : all_words) {
		auto it = word_to_index.find(word);
		if (it != word_to_index.end()) {
			int idx = it->second;
			cout << "Word: " << word << ", Index: " << idx << ", Vector (first 3): ";
			for (int i = 0; i < 3; ++i) {
				cout << embeddings[idx][i] << " ";
			}
			cout << endl;
		} else {
			cout << "Word: " << word << " NOT FOUND in embeddings" << endl;
		}
	}

	// Cleanup
	for (int i = 0; i < num_words; ++i) {
		delete[] embeddings[i];
	}
	delete[] embeddings;

	return 0;
}