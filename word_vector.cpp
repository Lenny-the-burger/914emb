#define VEC_SIZE 50

#include <cstring>
#include <vector>

struct alignas(64) word_vector {
	float data[VEC_SIZE];
};

// Load the vector for a given word index into dest
void VLOAD(word_vector& dest, const int src, const float* embedding) {
	std::memcpy(dest.data, &embedding[src * VEC_SIZE], sizeof(float) * VEC_SIZE);
}

void VSUB(word_vector& dest, const word_vector& a, const word_vector& b) {
	for (int i = 0; i < VEC_SIZE; ++i) {
		dest.data[i] = a.data[i] - b.data[i];
	}
}

void VADD(word_vector& dest, const word_vector& a, const word_vector& b) {
	for (int i = 0; i < VEC_SIZE; ++i) {
		dest.data[i] = a.data[i] + b.data[i];
	}
}

void VMEAN(word_vector& dest, const std::vector<word_vector>& vecs) {
	std::memset(dest.data, 0, sizeof(float) * VEC_SIZE);
	for (const auto& vec : vecs) {
		for (int i = 0; i < VEC_SIZE; ++i) {
			dest.data[i] += vec.data[i];
		}
	}
	for (int i = 0; i < VEC_SIZE; ++i) {
		dest.data[i] /= vecs.size();
	}
}