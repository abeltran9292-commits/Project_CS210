#include <algorithm>
#include <cassert>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct Pokemon {
    string name, type;
    int hp, attack, defense;
};

// Required structure 1: a linked list stores the player's current team.
class TeamList {
    struct Node { Pokemon value; unique_ptr<Node> next; Node(Pokemon p) : value(move(p)) {} };
    unique_ptr<Node> head;
    int size_ = 0;
public:
    bool add(const Pokemon& p) {
        if (contains(p.name)) return false;
        auto node = make_unique<Node>(p);
        node->next = move(head); head = move(node); ++size_;
        return true;
    }
    bool remove(const string& name) {
        Node* previous = nullptr;
        Node* current = head.get();
        while (current && current->value.name != name) { previous = current; current = current->next.get(); }
        if (!current) return false;
        if (previous) previous->next = move(current->next); else head = move(current->next);
        --size_; return true;
    }
    bool contains(const string& name) const { return find(name) != nullptr; }
    Pokemon* find(const string& name) const {
        for (Node* n = head.get(); n; n = n->next.get()) if (n->value.name == name) return &n->value;
        return nullptr;
    }
    vector<Pokemon> values() const { vector<Pokemon> out; for (Node* n=head.get(); n; n=n->next.get()) out.push_back(n->value); return out; }
    int size() const { return size_; }
};

// Required structure 2: a stack records battle actions for undo.
class ActionStack {
    vector<string> actions;
public:
    void push(string action) { actions.push_back(move(action)); }
    string pop() { if (actions.empty()) return "Nothing to undo."; string x=actions.back(); actions.pop_back(); return x; }
    bool empty() const { return actions.empty(); }
};

// Required structure 3: a queue controls turn order in a battle.
class TurnQueue {
    queue<string> turns;
public:
    void add(const string& name) { turns.push(name); }
    string next() { string name=turns.front(); turns.pop(); return name; }
    bool empty() const { return turns.empty(); }
};

// Required structure 4: custom chained hash table keyed by Pokémon name.
class PokemonHashTable {
    static constexpr size_t BUCKETS = 17;
    vector<vector<Pokemon>> buckets = vector<vector<Pokemon>>(BUCKETS);
    size_t index(const string& key) const { size_t h=0; for(char c:key) h=(h*31+static_cast<unsigned char>(c))%BUCKETS; return h; }
public:
    void insert(Pokemon p) { auto& bucket=buckets[index(p.name)]; for(auto& x:bucket) if(x.name==p.name){x=p;return;} bucket.push_back(move(p)); }
    const Pokemon* get(const string& name) const { const auto& b=buckets[index(name)]; for(const auto& p:b) if(p.name==name) return &p; return nullptr; }
};

// Required structure 5: a tree represents an evolution family.
struct EvolutionNode { string name; vector<unique_ptr<EvolutionNode>> children; explicit EvolutionNode(string n):name(move(n)){} };
class EvolutionTree {
    unique_ptr<EvolutionNode> root;
    void print(const EvolutionNode* n, int depth) const { if(!n)return; cout << string(depth*2,' ') << "- " << n->name << '\n'; for(const auto& c:n->children) print(c.get(), depth+1); }
public:
    explicit EvolutionTree(string rootName):root(make_unique<EvolutionNode>(move(rootName))){}
    EvolutionNode* find(EvolutionNode* n, const string& name) { if(!n)return nullptr; if(n->name==name)return n; for(auto& c:n->children) if(auto* found=find(c.get(),name)) return found; return nullptr; }
    void addEvolution(const string& parent, const string& child) { if(auto* p=find(root.get(),parent)) p->children.push_back(make_unique<EvolutionNode>(child)); }
    void display() const { print(root.get(),0); }
};

// Required structure 6: directed edges show which types are strong against others.
class TypeGraph {
    unordered_map<string, vector<string>> strongAgainst;
public:
    void addAdvantage(const string& from, const string& to) { strongAgainst[from].push_back(to); }
    bool isStrongAgainst(const string& from, const string& to) const {
        auto it=strongAgainst.find(from); if(it==strongAgainst.end()) return false;
        return find(it->second.begin(),it->second.end(),to)!=it->second.end();
    }
};

class PokemonManager {
    TeamList team; PokemonHashTable database; ActionStack history; TypeGraph typeGraph; EvolutionTree evolutions{"Charmander"};
    static void show(const Pokemon& p) { cout << p.name << " (" << p.type << ") HP=" << p.hp << " ATK=" << p.attack << " DEF=" << p.defense << '\n'; }
public:
    PokemonManager() {
        vector<Pokemon> starters={{"Pikachu","Electric",100,55,40},{"Charmander","Fire",95,52,43},{"Squirtle","Water",100,48,65},{"Bulbasaur","Grass",105,49,49},{"Charmeleon","Fire",130,64,58},{"Charizard","Fire",170,84,78}};
        for(auto p:starters) database.insert(p);
        typeGraph.addAdvantage("Water","Fire"); typeGraph.addAdvantage("Fire","Grass"); typeGraph.addAdvantage("Grass","Water"); typeGraph.addAdvantage("Electric","Water");
        evolutions.addEvolution("Charmander","Charmeleon"); evolutions.addEvolution("Charmeleon","Charizard");
    }
    bool addToTeam(const string& name) { const Pokemon* p=database.get(name); if(!p){cout<<"Pokémon not found.\n";return false;} if(team.add(*p)){history.push("Added "+name+" to team");return true;} cout<<"That Pokémon is already on the team.\n";return false; }
    void removeFromTeam(const string& name) { if(team.remove(name)){history.push("Removed "+name+" from team");cout<<name<<" removed.\n";} else cout<<"That Pokémon is not on the team.\n"; }
    void displayTeam() const { cout<<"\nYour team ("<<team.size()<<"):"<<'\n'; for(const auto& p:team.values()) show(p); if(team.size()==0)cout<<"(empty)\n"; }
    void search(const string& name) const { const Pokemon* p=database.get(name); if(p)show(*p); else cout<<"No Pokémon found.\n"; }
    void battle(const string& first, const string& second) {
        Pokemon* a=team.find(first); Pokemon* b=team.find(second); if(!a||!b){cout<<"Both Pokémon must be on your team.\n";return;}
        TurnQueue turns; turns.add(a->name); turns.add(b->name); int hpA=a->hp,hpB=b->hp; cout<<"\nBattle: "<<a->name<<" vs "<<b->name<<"\n";
        for(int round=1;round<=3 && hpA>0 && hpB>0;round++){ string attacker=turns.next(); string defender=turns.next(); Pokemon* ap=(attacker==a->name?a:b); int damage=max(1,ap->attack-(defender==a->name?a->defense:b->defense)/2); if(typeGraph.isStrongAgainst(ap->type,(defender==a->name?a:b)->type)) damage=static_cast<int>(ceil(damage*1.5)); if(defender==a->name)hpA-=damage;else hpB-=damage; cout<<"Round "<<round<<": "<<attacker<<" deals "<<damage<<" damage to "<<defender<<".\n"; turns.add(defender); turns.add(attacker);}
        string result=hpA==hpB?"draw":(hpA>hpB?a->name:b->name)+" has the advantage"; cout<<"Result: "<<result<<"\n"; history.push("Battle: "+first+" vs "+second); }
    void demo() { addToTeam("Pikachu"); addToTeam("Squirtle"); addToTeam("Charmander"); displayTeam(); cout<<"\nSearch result: "; search("Pikachu"); battle("Pikachu","Squirtle"); cout<<"\nEvolution tree:\n"; evolutions.display(); cout<<"Undo: "<<history.pop()<<"\n"; }
    void runTests() { assert(database.get("Pikachu")); assert(!database.get("MissingNo")); assert(addToTeam("Pikachu")); assert(!addToTeam("Pikachu")); assert(team.contains("Pikachu")); removeFromTeam("Pikachu"); assert(!team.contains("Pikachu")); assert(typeGraph.isStrongAgainst("Electric","Water")); cout<<"All tests passed.\n"; }
    void menu() { int choice; do { cout<<"\n1 Add  2 Remove  3 Show team  4 Search  5 Battle  6 Evolutions  7 Undo  0 Exit\nChoice: "; if(!(cin>>choice))return; string x,y; switch(choice){case 1:cout<<"Name: ";cin>>x;addToTeam(x);break;case 2:cout<<"Name: ";cin>>x;removeFromTeam(x);break;case 3:displayTeam();break;case 4:cout<<"Name: ";cin>>x;search(x);break;case 5:cout<<"First: ";cin>>x;cout<<"Second: ";cin>>y;battle(x,y);break;case 6:evolutions.display();break;case 7:cout<<history.pop()<<'\n';break;case 0:break;default:cout<<"Invalid choice.\n";}}while(choice!=0); }
};

int main(int argc, char** argv) { PokemonManager manager; if(argc>1 && string(argv[1])=="--test") manager.runTests(); else if(argc>1 && string(argv[1])=="--demo") manager.demo(); else manager.menu(); }
