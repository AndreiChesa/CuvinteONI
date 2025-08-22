#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

ifstream f("data.in");
ofstream g("data.out");

const int NMAX = 300005;
const int MOD = 1000000007;
int n, m, k;
long long values[NMAX];
long long rez = 1;
struct Node {
    int ap = 0;
    int fin = 0;
    int sons = 0;
    Node* node[26];
};

struct Trie
{
    Node* root;
};

void add(Trie* t, string word)
{
    int lung = word.length();

    Node* curr = t->root;
    curr->ap = 1;
    for (int i = 0; i < lung; i++)
    {
        if (curr->node[word[i] - 'a'] != NULL) {
            curr = curr->node[word[i] - 'a'];
        }
        else {
            Node* new_node = new Node();
            curr->node[word[i] - 'a'] = new_node;
            curr->sons += 1;
            curr->ap = 1;
            curr = new_node;
        }
    }
    curr->fin = 1;
}

int max_prefix_length(Trie* t, char word[]) {
    int len_word = strlen(word);

    Node* curr = t->root;
    int curr_prefix_length = 0;
    for (int i = 0; i < len_word; i++) {
        if (curr->node[word[i] - 'a'] == NULL) {
            return curr_prefix_length;
        }
        else {
            curr = curr->node[word[i] - 'a'];
            curr_prefix_length += 1;
        }
    }
    return curr_prefix_length;
}

long long expo(int n, int put)
{
    if (put == 0)
    {
        return 1;
    }
    long long valoare = expo(n, put / 2);
    if (put % 2 == 1)
    {
        return ((valoare * valoare) % MOD * n) % MOD;
    }
    return (valoare * valoare) % MOD;
}

long long calculeaza(Node* curent, int index, int goal)
{
    if (index == goal)
    {
        return 0;
    }

    long long sum = 0;
    for (int i = 0; i < k; i++)
    {
        ///daca e aparitie
        if (curent->node[i] != NULL)
        {
            if (curent->node[i]->fin == 0)
            {
                sum += calculeaza(curent->node[i], index + 1, goal);
            }
        }
        else {
            sum += expo(k, goal - index - 1);
        }
    }
    return sum % MOD;
}



void dfs(Node* nod, int inaltime)
{
    if (nod->fin == 1)
    {
        return;
    }

    for (int i = 0; i < k; i++)
    {
        if (nod->node[i] != NULL)
        {
            dfs(nod->node[i], inaltime + 1);
        }
        else {
            values[inaltime + 1]++;
        }
    }
}

int fr[NMAX];

int main()
{
    cin >> n >> m >> k;
    Trie* tri = new Trie();
    tri->root = new Node();
    for (int i = 1; i <= n; i++)
    {
        string s;
        cin >> s;
        add(tri, s);
    }

    dfs(tri->root, 0);

    int xmax = 0;
    for (int i = 1; i <= m; i++)
    {
		int x;
		cin >> x;
        
        xmax = max(xmax, x);
        fr[x]++;
    }

    /*
    for (int i = 1; i <= n; i++)
	{
        g << values[i] << " ";
	}
    g << '\n';
    */
    for(int i = 1;i<=xmax; i++)
	{
        values[i] = (1LL * values[i-1] * k + values[i]) % MOD;
        //g << values[i] << " ";
	}
    //g << '\n';

    int temp = 0;

    for (int i = 1; i <= xmax; i++)
    {
        temp = (1LL * temp * k) % MOD;
        values[i] = (values[i] - temp + MOD) % MOD;
        for (int j = 1; j <= fr[i]; j++)
        {
            rez = (rez * (values[i] + MOD - j + 1)) % MOD;
            temp++;
        }
        temp %= MOD;
    }
    
    
    /*
    for (int i = 1; i <= m; i++)
    {
        int x;
        f >> x;
        if (values[x] == 0)
        {
            values[x] = calculeaza(tri->root, 0, x);
        }
        else {
            values[x]--;
        }
        rez = (values[x] * rez) % MOD;
    }*/

    //g << max_prefix_length(tri, "aabcc");

    cout << rez;
    return 0;
}