//COMSC-210 | Lab 42 | Ahmad Dharhan

#include <iostream>
#include <algorithm>
#include <queue>
#include <unordered_map>
#include <fstream>
#include <stack>
#include <string>

using namespace std;

//Struct Definition
struct Song{
    int songID;
    string name;
    string artist;
    int year;
};

//LinkedList Node
struct Node{
    Song data;
    Node* next;
    Node* prev;
};

int main(){

    int CHOICE = 0;
    unordered_map<int, Song> hash_table;
    stack<Song> recentSongs;
    queue<Song> upcomingSongs;

    Node* head = nullptr;
    Node* tail = nullptr;

    //File Reading into Hash Table
    ifstream file("records.txt");

    if(!file.is_open()){
        cout << "Error! File could not be opened" << endl;
        return 1;
    }

    string line;
    Song s;

    //Using a temp class to read data in hash table
    while(file >> s.songID){
        file.ignore();

        getline(file, s.name, ',' );
        getline(file, s.artist,',');

        file >> s.year;

        hash_table[s.songID] = s;

        Node* newNode = new Node;

        newNode->data = s;
        newNode->next = nullptr;
        newNode->prev = tail;

        if(head == nullptr){
            head = newNode;
            tail = newNode;
        }
        else{
            tail->next = newNode;
            tail = newNode;
        }
    }

    while(CHOICE != 7){
        cout << "-----------------" << endl;
        cout << "PlayList Options" << endl;
        cout << "-----------------" << endl;
        
        cout << "1. Look Up Song" << endl;
        cout << "2. Add New Song To Playlist" << endl;
        cout << "3. View Playlist" << endl;
        cout << "4. View Recently Listened To Songs" << endl;
        cout << "5. View Upcoming Songs" << endl;
        cout << "6. Play Next Song" << endl;
        cout << "7. END" << endl;

        cout << "Enter Choice: ";
        cin >> CHOICE;

        while(cin.fail()){
            cin.clear();
            cin.ignore(1000,'\n');

            cout << "Invalid input: Enter a number! ";
            cin >> CHOICE;
        }

        switch(CHOICE){
            case(1):{
                int ID;
                char answer;
                cout << "Enter Song ID (100-119): ";
                cin >> ID;
                cout << endl;

                auto it = hash_table.find(ID);

                if(it != hash_table.end()){
                    cout << "Song Found!" << endl;
                    cout << "Name:" << it->second.name << endl;
                    cout << "Artist: " << it->second.artist << endl;
                    cout << "Year Released: " << it->second.year << endl;
                }
                else{
                    cout << "Invalid ID entered! Song Not Found" << endl;
                    break;
                }
                    
                cout << "Did you recently listen to this song? (Y/N): ";
                cin >> answer;
                if(answer == 'Y' || answer == 'y'){
                    recentSongs.push(it->second);
                    cout << "Song added to Recently Listened List" << endl;
                }

                cout << "Would you like to add this song to Upcoming List? (Y/N) ";
                cin >> answer;

                if(answer == 'Y' || answer == 'y'){
                    upcomingSongs.push(it->second);
                    cout << "Song Added To Upcoming Songs" << endl;
                }
            }

                break;
            case(2):{

                Node* newNode = new Node;

                cout << "Enter Song ID: ";
                cin >> newNode->data.songID;
                cin.ignore();

                cout << "Enter Song Name: ";
                getline(cin, newNode->data.name);

                cout << "Enter Artist: ";
                getline(cin, newNode->data.artist);

                cout << "Enter Year Released: ";
                cin >> newNode->data.year;

                hash_table[newNode->data.songID] = newNode->data;

                newNode->next = nullptr;
                newNode->prev = tail;

                if(head == nullptr){
                    head = newNode;
                    tail = newNode;
                }
                else{
                    tail->next = newNode;
                    tail = newNode;
                }

                cout << "Song successfully added to playlist!" << endl;

            }
                break;

            case(3):{

                if(head == nullptr){
                    cout << "Playlist is empty!" << endl;
                }
                else{
                    Node* current = head;

                    cout << "----------------" << endl;
                    cout << "\nYour Playlist: " << endl;

                    while(current != nullptr){

                        cout << "Song ID: " << current->data.songID << endl;
                        cout << "Name: " << current->data.name << endl;
                        cout << "Artist: " << current->data.artist << endl;
                        cout << "Year Released: " << current->data.year << endl;

                        cout << "------------------" << endl;

                        current = current->next;

                    }
                }
            }
                break;
            case(4):{

                if(recentSongs.empty()){
                    cout << "No songs recently listened to" << endl;
                }
                else{

                    cout << "Recently Listened Songs: " << endl;

                    stack<Song> temp = recentSongs;

                    while(!temp.empty()){
                        cout << "Song ID: " << temp.top().songID << endl;
                        cout << "Name: " << temp.top().name << endl;
                        cout << "Artist: " << temp.top().artist << endl;
                        cout << "Year Released: " << temp.top().year << endl;

                        cout << "----------------" << endl;

                        temp.pop();
                    }
                }
            }
                break;
            case(5):{
                if(upcomingSongs.empty()){
                    cout << "No Upcoming Songs!" << endl;
                }

                else{
                    cout << endl;
                    cout << "------------------" << endl;
                    cout << "Upcoming Songs: " << endl;

                    queue<Song> temp = upcomingSongs;

                    while(!temp.empty()){
                        cout << "Song ID: " << temp.front().songID << endl;
                        cout << "Name: " << temp.front().name << endl;
                        cout << "Artist: " << temp.front().artist << endl;
                        cout << "Year Released: " << temp.front().year << endl;

                        cout << "----------------" << endl;

                        temp.pop();
                    }
                }
            }
                break;
            case(6):{
                if(upcomingSongs.empty()){
                    cout << "No Upcoming Songs!" << endl;
                }

                else{
                    Song currentSong = upcomingSongs.front();

                    cout << "Now Playing: " << endl;
                    cout << "Song ID: " << currentSong.songID << endl;
                    cout << "Name: " << currentSong.name << endl;
                    cout << "Artist: " << currentSong.artist << endl;
                    cout << "Year Released: " << currentSong.year << endl;

                    recentSongs.push(currentSong);

                    upcomingSongs.pop();

                    cout << "Song moved to Recently Listened!" << endl;

                    }
                }
                break;
            case(7):{
                Node* current = head;

                while(current != nullptr){
                    Node* nextNode = current->next;
                    delete current;
                    current = nextNode;
                }

                cout << "Exiting playlist" << endl;
                return 0;
            }
            default:
                cout << "You entered an invalid choice! Try Again" << endl;
                break;
        }
    }

}