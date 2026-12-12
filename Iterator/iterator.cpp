/*
Iterator (Behavioral)

Gives a standard way to go through the elements of a collection one by one
without exposing how the collection stores them (array, linked list, tree...).

Use when: you want several ways to traverse the same collection
(in order, shuffled, filtered), or you want to hide internal storage.

   Playlist (Aggregate) --createIterator()--> SongIterator
                                               /          \
                                   SequentialIterator   ShuffleIterator

Interview note: in C++ the STL already follows this pattern: every container
has begin()/end() iterators and range-for uses them. Playlist below also
exposes begin()/end() so `for (auto& song : playlist)` works.
*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

class SongIterator {
public:
    virtual bool hasNext() = 0;
    virtual string next() = 0;
    virtual ~SongIterator() = default;
};

class SequentialIterator : public SongIterator {
private:
    const vector<string>& songs;
    size_t index = 0;

public:
    SequentialIterator(const vector<string>& songs) : songs(songs) {}

    bool hasNext() override { return index < songs.size(); }
    string next() override { return songs[index++]; }
};

class ShuffleIterator : public SongIterator {
private:
    const vector<string>& songs;
    vector<size_t> order;
    size_t index = 0;

public:
    ShuffleIterator(const vector<string>& songs, unsigned seed) : songs(songs) {
        for (size_t i = 0; i < songs.size(); i++) order.push_back(i);
        shuffle(order.begin(), order.end(), mt19937(seed)); // collection itself is untouched
    }

    bool hasNext() override { return index < order.size(); }
    string next() override { return songs[order[index++]]; }
};

class Playlist {
private:
    vector<string> songs; // could change to a linked list without affecting clients

public:
    void addSong(string song) { songs.push_back(song); }

    SongIterator* createIterator() { return new SequentialIterator(songs); }
    SongIterator* createShuffleIterator(unsigned seed) { return new ShuffleIterator(songs, seed); }

    // STL-style iteration
    vector<string>::const_iterator begin() const { return songs.begin(); }
    vector<string>::const_iterator end() const { return songs.end(); }
};

int main() {
    Playlist playlist;
    playlist.addSong("Kesariya");
    playlist.addSong("Tum Hi Ho");
    playlist.addSong("Apna Bana Le");
    playlist.addSong("Chaleya");

    cout << "In order:" << endl;
    SongIterator* it = playlist.createIterator();
    while (it->hasNext()) cout << "  " << it->next() << endl;
    delete it;

    cout << "Shuffled:" << endl;
    SongIterator* shuffled = playlist.createShuffleIterator(42);
    while (shuffled->hasNext()) cout << "  " << shuffled->next() << endl;
    delete shuffled;

    cout << "Range-for (STL iterator):" << endl;
    for (const string& song : playlist) cout << "  " << song << endl;

    return 0;
}
