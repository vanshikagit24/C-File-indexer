#include <bits/stdc++.h>
using namespace std;

//user-defined template
template <typename K, typename V>
struct MinHeapCompare {
    bool operator()(const pair<K, V>& a, const pair<K, V>& b) const {
        return a.second > b.second;
    }
};

//abstract Query class
class Query {
    public:
    virtual ~Query(){}
    virtual void execute() = 0;
};

//reads content of the file in fixed buffer-size specified by the user.
class ReadFileBuffer{

    private:
    ifstream file;
    vector<char> buffer;
    streamsize char_read;

    public:
    ReadFileBuffer(string filepath, int buffer_size){

        if( buffer_size < 256*1024 || buffer_size > 1024*1024){
            throw invalid_argument("Buffer size must be between 256KB and 1024KB!");
        }

        buffer.resize(buffer_size);
        file.open(filepath);

        if(!file.is_open()){
            throw runtime_error("Error: File could not be opened!");
        }

        char_read = 0;  
    }

    bool readNextChunk(){

        file.read( buffer.data(), buffer.size());
        char_read = file.gcount();

        return char_read > 0;
    }

    vector<char>& getBuffer(){
        return buffer;
    }

    streamsize getChar_read(){
        return char_read;
    }

    ~ReadFileBuffer(){
        if(file.is_open()){
            file.close();
        }
    }
};
//class for version-indexing.
class VersionedIndex {

    private:
    unordered_map<string, int> wordCounts;

    public:
    void addWord(string& word){
        wordCounts[word]++;
    }

    void addWord(string& word, int count){
        wordCounts[word] += count;
    }

    int getCount(string& word){

        auto it = wordCounts.find(word);
        if( it == wordCounts.end()){
            return 0;
        }
        return it->second;
    }

    unordered_map<string, int>& getMap(){
        return wordCounts;
    }
};

//class for tokenization.
class Tokenizer{

    private:
    string current_word;
    VersionedIndex & index;

    public:
    Tokenizer(VersionedIndex & id) : index(id), current_word(""){}

    void process(const vector<char>& buffer, int char_read){

        for(int i=0; i<char_read; i++){

            char c = buffer[i];
            if( (c >= 'a' && c <= 'z') || (c >='0' && c<='9')){
                current_word += (c);
            }
            else if( c>='A' && c<='Z'){
                current_word += (c+32);
            }
            else{
                if(!current_word.empty()){
                    index.addWord(current_word);
                    current_word.clear();
                }
            }
        }
    }

    void finalParsing(){
        if(!current_word.empty()){
            index.addWord(current_word);
            current_word="";
        }
    }
};

//Query class for wordcount
class WordCount : public Query{

    private:
    string word;
    VersionedIndex& index;
    string versionName;

    public:
    WordCount(string& w, VersionedIndex& id, string version) : word(w), index(id), versionName(version){}
    void execute(){
        int count = index.getCount(word);
        cout << "Version: " << versionName<<'\n';
        cout << "WordCount Result: " <<count<<'\n';
    }
};

//Query class for DiffQuery
class DiffQuery : public Query{

    private:
    VersionedIndex& index1;
    VersionedIndex& index2;
    string version1;
    string version2;
    string word;

    public:
    DiffQuery(VersionedIndex& id1, VersionedIndex& id2, string& w, string v1, string v2) : index1(id1), index2(id2), word(w), version1(v1), version2(v2){}

    void execute(){
        
        int count1 = index1.getCount(word);
        int count2 = index2.getCount(word);
        int diff = count2 - count1;
        cout <<"Version1: " << version1<< '\n';
        cout <<"Version2: " << version2<< '\n';
        cout << "DiffQuery Result(v2-v1): "<<diff<<'\n';     
    }
};

//Query class for Top K Frequent words.
class TopKQuery : public Query{

    private:
    VersionedIndex& index;
    int k;
    string versionName;

    public:
    TopKQuery(VersionedIndex& id, int kvalue, string version) : index(id), k(kvalue), versionName(version){}

    void execute(){

        priority_queue<pair<string, int>, vector<pair<string, int>>, MinHeapCompare<string, int>> minHeap;
        auto& wordMap = index.getMap();

        for(auto& pair: wordMap){
            minHeap.push(pair);
            if(minHeap.size() > k){
                minHeap.pop();
            }
        }

        vector<pair<string, int>> topK;
        while(!minHeap.empty()){
            topK.push_back(minHeap.top());
            minHeap.pop();
        }

        reverse(topK.begin(), topK.end());
        cout << "Version: "<< versionName << '\n';
        cout << "Top" << " "<< k<<" "<<"Words"<< '\n';
        for(auto& pair: topK){
            cout << pair.first<<":"<<pair.second<<'\n';
        }
    }
};

VersionedIndex indexfromfile(string& filepath, int buffer_size){

    VersionedIndex index;
    Tokenizer tokenizer(index);
    ReadFileBuffer reader(filepath, buffer_size);
    
    while(reader.readNextChunk()){
        tokenizer.process(reader.getBuffer(), reader.getChar_read());
    }
    tokenizer.finalParsing();
    return index;
}

int main(int argc, char* argv[]){

    string queryType = "";
    string Word = "";
    string file1 = "";
    string file2 = "";
    string version1 = ""; 
    string version2 = ""; 

    int bufferSize = 256*1024;
    int k = 10;       
    int i = 1;
    while(i < argc){

        string arg = argv[i];
        if(i + 1 < argc){

            if(arg == "--query"){
                queryType = argv[++i];
            }

            else if(arg == "--word"){
                Word = argv[++i];
            }

            else if(arg == "--file" || arg == "--file1"){
                file1 = argv[++i];
            }

            else if(arg == "--file2"){
                file2 = argv[++i];
            }

            else if(arg == "--version" || arg == "--version1"){
                version1 = argv[++i];
            }

            else if(arg == "--version2"){
                version2 = argv[++i];
            }

            else if(arg == "--buffer"){
                bufferSize = stoi(argv[++i])*1024;
            }

            else if(arg == "--top"){
                k = stoi(argv[++i]);
            } 

            else{
                cerr << "Warning: Unknown argument ignored: " << arg << "\n";
            }
        } 
        else{
            std::cerr << "Error: Flag " << arg << " is missing a value.\n";
            return 1;
        }
        i++;
    }

    if(queryType.empty() || file1.empty()){

        cerr << "Error: --query and --file are required arguments.\n";
        return 1;
    }

    auto startTime = chrono::high_resolution_clock::now();
    Query* query = nullptr; 
    unordered_map<string, VersionedIndex> versions;

    for(char &c: Word){
        c = tolower(c);
    }

    try{

        if(queryType == "word"){
            if(version1.empty())
            throw invalid_argument("--version is required");
            versions[version1] = indexfromfile(file1, bufferSize);
            query = new WordCount(Word, versions[version1], version1);
        } 

        else if(queryType == "top"){
            if(version1.empty())
            throw invalid_argument("--version is required"); 
            versions[version1] = indexfromfile(file1, bufferSize);
            query = new TopKQuery(versions[version1], k, version1);
        }

        else if(queryType == "diff"){
            if(version1.empty() || version2.empty())
            throw invalid_argument("--version1 and --version2 are required");
            versions[version1] = indexfromfile(file1, bufferSize);
            versions[version2] = indexfromfile(file2, bufferSize);
            query = new DiffQuery(versions[version1], versions[version2], Word, version1, version2);
        }

        if(query != nullptr){
            query->execute();
            delete query; 
        }
    } 

    catch(const invalid_argument& e){
        cerr << "Invalid Argument Error: " << e.what() << '\n';
        return 1;
    }

    catch(const runtime_error& e){
        cerr << "Runtime Error: " << e.what() << '\n';
        return 1;
    }

    catch(const exception& e){
        cerr << "An unexpected error occurred: " << e.what() << '\n';
        return 1;
    }

    auto end_time = chrono::high_resolution_clock::now();
    chrono::duration<double> elapsed = end_time - startTime;
    cout << "Buffer Size: " << bufferSize / 1024 << " KB\n";
    cout << "Execution Time: " << elapsed.count() << " seconds\n";

    return 0;
}



