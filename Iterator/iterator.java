/*
Iterator (Behavioral)

Gives a standard way to go through the elements of a collection one by one
without exposing how the collection stores them (array, linked list, tree...).

Use when: you want several ways to traverse the same collection
(in order, shuffled, filtered), or you want to hide internal storage.

   Playlist (Iterable) --iterator()--> Iterator<String>
                                        /          \
                            SequentialIterator   ShuffleIterator

Interview note: Java builds this in: java.util.Iterator (hasNext/next) and
Iterable (iterator()). Implementing Iterable makes for-each loops work.
*/

import java.util.*;

class SequentialIterator implements Iterator<String> {
    private final List<String> songs;
    private int index = 0;

    public SequentialIterator(List<String> songs) {
        this.songs = songs;
    }

    @Override
    public boolean hasNext() { return index < songs.size(); }

    @Override
    public String next() {
        if (!hasNext()) throw new NoSuchElementException();
        return songs.get(index++);
    }
}

class ShuffleIterator implements Iterator<String> {
    private final List<String> songs;
    private final List<Integer> order = new ArrayList<>();
    private int index = 0;

    public ShuffleIterator(List<String> songs, long seed) {
        this.songs = songs;
        for (int i = 0; i < songs.size(); i++) order.add(i);
        Collections.shuffle(order, new Random(seed)); // collection itself is untouched
    }

    @Override
    public boolean hasNext() { return index < order.size(); }

    @Override
    public String next() {
        if (!hasNext()) throw new NoSuchElementException();
        return songs.get(order.get(index++));
    }
}

class Playlist implements Iterable<String> {
    private final List<String> songs = new ArrayList<>(); // could change to LinkedList without affecting clients

    public void addSong(String song) { songs.add(song); }

    @Override
    public Iterator<String> iterator() { return new SequentialIterator(songs); }

    public Iterator<String> shuffleIterator(long seed) { return new ShuffleIterator(songs, seed); }
}

class Main {
    public static void main(String[] args) {
        Playlist playlist = new Playlist();
        playlist.addSong("Kesariya");
        playlist.addSong("Tum Hi Ho");
        playlist.addSong("Apna Bana Le");
        playlist.addSong("Chaleya");

        System.out.println("In order:");
        Iterator<String> it = playlist.iterator();
        while (it.hasNext()) System.out.println("  " + it.next());

        System.out.println("Shuffled:");
        Iterator<String> shuffled = playlist.shuffleIterator(42);
        while (shuffled.hasNext()) System.out.println("  " + shuffled.next());

        System.out.println("For-each (uses iterator() under the hood):");
        for (String song : playlist) System.out.println("  " + song);
    }
}
