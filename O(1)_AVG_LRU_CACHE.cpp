#include <iostream>
#include <list>
#include <optional>
#include <string>
#include <unordered_map>

using namespace std;

class LruCache {
    public:
        LruCache(int capacity) : m_capacity(capacity) {
        }

        optional<string> get(char key) {
            if (m_cache.find(key) == m_cache.end()) return nullopt;
            
            //! Get direct access to the kv-pair in the list
            list<pair<char,string>>::iterator it = m_cache[key];
            //! Grab our return value
            string value = it->second;
            //! Update the list, this is a "USE"
            //! Move this element to the front
            m_listRecency.splice(m_listRecency.begin(),  //! move in front of first element
                                 m_listRecency,          //! of this very list
                                 it                      //! this node
            );
            //! No need to evict in GET

            return value;
        }

        void put (char key, string value) {
            //! KV-pair not in the list - may need to evict
            if (m_cache.find(key) == m_cache.end()) {
                //! At capacity, need to evict before adding another
                if (m_cache.size() == m_capacity) {
                    pair<char,string> evictKV = m_listRecency.back();
                    m_listRecency.pop_back();
                    m_cache.erase(evictKV.first);
                }
                pair<char,string> kvPair = {key,value};
                m_listRecency.push_front(kvPair);
                m_cache[key] = m_listRecency.begin();
            } else { //! KV-pair already in the list
                list<pair<char,string>>::iterator it = m_cache[key];
                //! Update the list, this is a "USE"
            //! Move this element to the front
            m_listRecency.splice(m_listRecency.begin(),  //! move in front of first element
                                 m_listRecency,          //! of this very list
                                 it                      //! this node
            );
            //! No need to evict here either, cache size did not change
            }
        }

    private:
        //! Cache simulated Keys are char, Values are strings
        unordered_map<char, list<pair<char,string>>::iterator> m_cache;
        list<pair<char,string>> m_listRecency;
        const int m_capacity;
};

int main () {
    LruCache cache(3); //! capacity 3 arbitrarily
    return 0;
}
