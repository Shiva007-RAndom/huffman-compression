#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <iomanip>
#include <numeric>

// ── Huffman Tree Node ─────────────────────────────────────────────
struct HNode {
    char ch;
    int freq;
    HNode* left;
    HNode* right;
    HNode(char c, int f, HNode* l = nullptr, HNode* r = nullptr)
        : ch(c), freq(f), left(l), right(r) {}
};

// Min-heap comparator
struct Compare {
    bool operator()(HNode* a, HNode* b) { return a->freq > b->freq; }
};

// ── Build frequency map ───────────────────────────────────────────
std::unordered_map<char, int> buildFreqMap(const std::string& text) {
    std::unordered_map<char, int> freq;
    for (char c : text) freq[c]++;
    return freq;
}

// ── Build Huffman tree using priority queue ───────────────────────
HNode* buildTree(const std::unordered_map<char, int>& freqMap) {
    std::priority_queue<HNode*, std::vector<HNode*>, Compare> pq;
    for (auto& [ch, freq] : freqMap)
        pq.push(new HNode(ch, freq));

    // Edge case: single unique character
    if (pq.size() == 1) {
        HNode* only = pq.top(); pq.pop();
        pq.push(new HNode('\0', only->freq, only, nullptr));
    }

    while (pq.size() > 1) {
        HNode* l = pq.top(); pq.pop();
        HNode* r = pq.top(); pq.pop();
        pq.push(new HNode('\0', l->freq + r->freq, l, r));
    }
    return pq.top();
}

// ── Generate prefix codes ─────────────────────────────────────────
void buildCodes(HNode* node, const std::string& prefix,
                std::unordered_map<char, std::string>& codes) {
    if (!node) return;
    if (node->ch != '\0') {
        codes[node->ch] = prefix.empty() ? "0" : prefix;
        return;
    }
    buildCodes(node->left,  prefix + "0", codes);
    buildCodes(node->right, prefix + "1", codes);
}

// ── Encode ────────────────────────────────────────────────────────
std::string encode(const std::string& text,
                   const std::unordered_map<char, std::string>& codes) {
    std::string bits;
    for (char c : text) bits += codes.at(c);
    return bits;
}

// ── Decode ────────────────────────────────────────────────────────
std::string decode(const std::string& bits, HNode* root) {
    std::string result;
    HNode* cur = root;
    for (char b : bits) {
        cur = (b == '0') ? cur->left : cur->right;
        if (cur->ch != '\0') { result += cur->ch; cur = root; }
    }
    return result;
}

// ── Free tree memory ──────────────────────────────────────────────
void freeTree(HNode* node) {
    if (!node) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}

// ── Run one example, return compression % ────────────────────────
double runExample(int idx, const std::string& label, const std::string& text) {
    auto freqMap = buildFreqMap(text);
    HNode* tree  = buildTree(freqMap);

    std::unordered_map<char, std::string> codes;
    buildCodes(tree, "", codes);

    std::string encoded = encode(text, codes);
    std::string decoded = decode(encoded, tree);

    int origBits = text.size() * 8;
    int compBits = encoded.size();
    double saved = (1.0 - (double)compBits / origBits) * 100.0;

    std::cout << std::setw(2) << idx << ". [" << label << "]\n";
    std::cout << "    Input     : " << text.substr(0, 60)
              << (text.size() > 60 ? "..." : "") << "\n";
    std::cout << "    Chars     : " << text.size()
              << "  |  Unique: " << freqMap.size() << "\n";
    std::cout << "    Original  : " << origBits << " bits\n";
    std::cout << "    Compressed: " << compBits  << " bits\n";
    std::cout << "    Saved     : " << std::fixed << std::setprecision(2)
              << saved << "%\n";
    std::cout << "    Lossless  : " << (decoded == text ? "YES ✓" : "NO ✗") << "\n";
    std::cout << "\n";

    freeTree(tree);
    return saved;
}

int main() {
    std::cout << "============================================\n";
    std::cout << "       HUFFMAN TEXT COMPRESSION — C++      \n";
    std::cout << "============================================\n\n";

    // 10 diverse examples
    std::vector<std::pair<std::string, std::string>> examples = {
        {"pangram",       "the quick brown fox jumps over the lazy dog"},
        {"high repeat",   "aaaaaaaaaaaabbbbbbbbccccddddeeee"},
        {"lorem ipsum",   "Lorem ipsum dolor sit amet, consectetur adipiscing elit. Sed do eiusmod tempor incididunt."},
        {"single char",   "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"},
        {"binary-like",   "00110101110001010101111000110101001011"},
        {"dna sequence",  "ATCGATCGATCGTTAACCGGAATTCCGGAATTCGATCG"},
        {"json-like",     "{\"name\":\"Alice\",\"age\":30,\"city\":\"Wonderland\"}"},
        {"english prose", "To be or not to be, that is the question. Whether tis nobler in the mind to suffer."},
        {"low entropy",   "abababababababababababababababab"},
        {"high entropy",  "The five boxing wizards jump quickly. Pack my box with five dozen liquor jugs."}
    };

    std::vector<double> savings;
    for (int i = 0; i < (int)examples.size(); i++) {
        double s = runExample(i + 1, examples[i].first, examples[i].second);
        savings.push_back(s);
    }

    double avg = std::accumulate(savings.begin(), savings.end(), 0.0) / savings.size();

    std::cout << "============================================\n";
    std::cout << "  SUMMARY\n";
    std::cout << "--------------------------------------------\n";
    for (int i = 0; i < (int)savings.size(); i++) {
        std::cout << "  Example " << std::setw(2) << (i+1)
                  << " [" << examples[i].first << "]"
                  << std::string(14 - examples[i].first.size(), ' ')
                  << ": " << std::fixed << std::setprecision(2)
                  << savings[i] << "%\n";
    }
    std::cout << "--------------------------------------------\n";
    std::cout << "  Average compression saved: "
              << std::fixed << std::setprecision(2) << avg << "%\n";
    std::cout << "============================================\n";

    return 0;
}
