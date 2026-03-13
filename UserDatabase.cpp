#include "UserDatabase.h"

// load factor of 0.75 and hash table size of 11.
UserDatabase::UserDatabase()
{
    _load_factor = 0.75;
	_size = 0;
	_userTable = vector<UserNode*>(11,NULL);
	size_t c = capacity();
    cout << c << endl;
    _dummy =  new UserNode("DUMMY");
}

// load factor of load and hash table size of s
UserDatabase::UserDatabase(size_t s, double load)
{   
    if(s == 0) s = 11;
	_load_factor = load;
	_size = 0;
	// initialize usertable vector
	_userTable = vector<UserNode*>(s,NULL);
	_dummy =  new UserNode("DUMMY");
}


UserDatabase::~UserDatabase()
{
    for (size_t i = 0; i < _userTable.size(); i++) {
        if (_userTable[i] != NULL &&_userTable[i] != _dummy ) {
            delete _userTable[i]; 
            
        }
    }
    delete _dummy;
}


size_t UserDatabase::size() const
{
    
	return _size;
}

size_t UserDatabase::capacity() const
{
	return _userTable.size();

}

bool UserDatabase::isEmpty() const
{
	if(_size == 0) return true;
	else return false;
}




/*
Checks the current load of the hash table against the load factor, 
and resize the table to its current capacity times 2 plus 1 if required. 
Then add the user to the hash table. 
Should throw UsernameTakenException instead if the username was already taken by another user.
*/


/*
As the table becomes fuller, the linear probing causes longer search times for both insertions and 
lookups. To maintain efficiency, the load factor (the ratio of occupied slots to the table’s size) 
is kept below a threshold (e.g., 0.7). Before adding a new element, the load factor is checked. 
If it exceeds the threshold:
• The table is resized to a new size, typically computed as new size = 2 · old size + 1.
• All existing elements are rehashed and reinserted into the resized table, 
as the hash function depends on the table’s size. 
*/

void UserDatabase::addUser(string username) 
{


    try 
    {
        getUser(username);  
        throw UsernameTakenException(username);  
    }
    catch(UserDoesNotExistException&)
    {
        
        double check = (double)_size / capacity();
        if(check > _load_factor)
        {   
            resize(capacity() * 2 + 1);
        }
        
        size_t c = capacity();
        size_t index = hashFunction(username, c);
        size_t start_index = index;
        UserNode* new_user = new UserNode(username); 

       
        if(_userTable[index] == NULL || _userTable[index] == _dummy) 
        {
            _userTable[index] = new_user;
            _size++;
            return;
        }
        
        
        while(_userTable[index] != NULL && _userTable[index] != _dummy)
        {
            index = (index + 1) % c;
            if(index == start_index) break; 
        }
        
        if(_userTable[index] == NULL || _userTable[index] == _dummy)
        {
            _userTable[index] = new_user;
            _size++;
            return;
        }
    }
    

   

}

/*Removes the user with the given username. 
You should also remove the user from the follows list of all
other users. Throws a UserDoesNotExistException if no such user exists. */
void UserDatabase::removeUser(string username)
{
	bool check = userExists(username);
	if(!check) throw UserDoesNotExistException(username);
	
	for(size_t i = 0; i < capacity(); i++)
	{
	    if(_userTable[i] == NULL || _userTable[i] == _dummy) continue;
	    
	    if(userFollows(_userTable[i]->username,username)) unfollow(_userTable[i]->username,username);
	}
	
	for(size_t i = 0; i < capacity(); i++)
	{
	    if(_userTable[i] == NULL || _userTable[i] == _dummy) continue;
	    if(_userTable[i]->username == username)
	    {
	       
	        delete _userTable[i];     // Silinen kullanıcı için bellek serbest bırakılır
            _userTable[i] = _dummy;   // DUMMY atanır
            _size--;
            break;
	    }
	}
	
	
	
	
	
}


// Returns the pointer to the user with the given username. 
// Throws a UserDoesNotExistException if no such user exists.
UserNode* UserDatabase::getUser(string username) const
{
    size_t c = capacity();
	size_t index = hashFunction(username, c);
	if(_userTable[index] != NULL && _userTable[index] != _dummy && _userTable[index]->username == username) 
	    return _userTable[index];
	
	size_t start_index = index;
	while(true)
	{   if(_userTable[index] != NULL)
    	    if(_userTable[index] != _dummy && _userTable[index]->username == username) return _userTable[index];
    	index = (index + 1) % c;
	    
	    if(index == start_index) break;
	}
	
	throw UserDoesNotExistException(username); 
}


// Resizes the hash table to size, and rehashes the contents of the hash table
void UserDatabase::resize(size_t size)
{
    if (_size == 0) return;
   vector<UserNode*> new_userTable(size, NULL);
   size_t capa = capacity();
   _size = 0;
   
   for(size_t i = 0; i < capa; i++)
   {
       if(_userTable[i] == NULL || _userTable[i] == _dummy) continue;
       
       
       
       size_t new_index = hashFunction(_userTable[i]->username,size);
       if(new_userTable[new_index]== NULL)
       {
           new_userTable[new_index] = _userTable[i];
           _size++;
       }
       
       else // do linear probing
       {
           size_t start_index = new_index;
           while(new_userTable[new_index] != NULL)
           {
               new_index = (new_index + 1) % size;
               if(new_index == start_index) break;
           }
           
           new_userTable[new_index] = _userTable[i];
           _size++;
       }
   }

    
    
    _userTable = new_userTable; 
    
    
    
}
    
    
	



/* Adds username2 to the bottom of the follow list of the user with the username username1. 
Throws a UserDoesNotExistException instead if either of the users does not exists. 
Throws a RedundantActionException with follow=true instead it user with the username username1 
already follows the user with the username username2. */

void UserDatabase::follow(string username1, string username2)
{
	bool exists1 = userExists(username1);
	bool exists2 = userExists(username2);
	if (!exists1) throw UserDoesNotExistException(username1);
	if(!exists2) throw UserDoesNotExistException(username2);
	
	bool follows = userFollows(username1,username2);
	if(follows) throw RedundantActionException(username1, username2, follows);
	
	UserNode *user = getUser(username1);
	(user->follows).push_back(username2);
	
	

    
}
/*Removes username2 from the follow list of the user with the username username1. 
Throws a UserDoesNotExistException instead if either of the users does not exist. 
Throws a RedundantActionException with follow=false instead it user with the username username1 
already does not follow the user with the username username2. */

void UserDatabase::unfollow(string username1, string username2)
{
    bool exists1 = userExists(username1);
	bool exists2 = userExists(username2);
	if (!exists1) throw UserDoesNotExistException(username1);
	if(!exists2) throw UserDoesNotExistException(username2);
	
	bool check = userFollows(username1,username2);
	if(!check) throw RedundantActionException(username1, username2, check);
	
	

	UserNode *user = getUser(username1);
	vector<string>& follow_list = user->follows;
	
	size_t index_to_be_deleted = -1;
    for (size_t i = 0; i < follow_list.size(); i++) {
        if (follow_list[i] == username2) {
            index_to_be_deleted = i;
            break;
        }
    }
    
    
    if (index_to_be_deleted != -1) {
        follow_list.erase(follow_list.begin() + index_to_be_deleted);
    }
}

/*Returns true is the user with the given username exists in the hash table, returns false otherwise. */

bool UserDatabase::userExists(string username) const
{
    try {
        getUser(username);
        return true;
    } catch (UserDoesNotExistException&) {
        return false;
    }
}


/*
Return true if the user with the username username1 follows the user with the username username2, 
returns false otherwise. Throws a UserDoesNotExistException instead if either of the users does not exist. */

bool UserDatabase::userFollows(string username1, string username2) const
{
	bool exists1 = userExists(username1);
	bool exists2 = userExists(username2);
	if(!exists1) throw UserDoesNotExistException(username1);
	if(!exists2) throw UserDoesNotExistException(username2);
	
	UserNode *user = getUser(username1);
	vector<string> follow_list = user->follows;
	for(size_t i = 0; i < follow_list.size(); i++)
	{
	    if(follow_list[i] == username2) return true;
	}
	return false;
}


/*Returns the number of users that follows the user with the given username. Throws a
UserDoesNotExistException if no such user exists. */
size_t UserDatabase::userFollowerCount(string username) const
{
    if (!userExists(username)) {
        throw UserDoesNotExistException(username);
    }
    
    int follower_count = 0;
    for(size_t i = 0; i < capacity(); i++)
    {
        if(_userTable[i] == NULL || _userTable[i] == _dummy) continue;
        
        vector<string>& list = _userTable[i]->follows;
        for(size_t j = 0; j < list.size(); j++)
        {
            if(list[j] == username) follower_count++;
        }
    }
    return follower_count;
}

/*Returns the number of users the user with the given username follows. 
Throws a UserDoesNotExistException if no such user exists. */
size_t UserDatabase::userFollowsCount(string username) const
{
	UserNode *user = getUser(username);
	return (user->follows).size();
	
}


/*Returns the list of user in the order of their location in the hash table. */
vector<string> UserDatabase::getUserList() const
{
    vector<string> users;
    for(size_t i = 0; i < capacity(); i++)
    {
        if(_userTable[i] == NULL || _userTable[i] == _dummy) continue;
        
        users.push_back(_userTable[i]->username);
    }
    return users;
}

/* Prints the adjacency matrix of the users. Users are ordered by their location in the hash table.*/
void UserDatabase::printAdjacencyMatrix() const
{
    size_t rows = _size;
    size_t cols = _size;
    vector<vector<int> > matrix(rows, vector<int>(cols, 0));
    
    
 
    size_t k = 0;
    for(size_t i = 0; i < capacity(); i++)
    {
        if(_userTable[i] != NULL && _userTable[i] != _dummy)
        {
            vector<string> follows_list = _userTable[i]->follows;
            for(size_t j = 0; j < follows_list.size(); j++)
            {
                size_t index = findUserIndex(follows_list[j]);
                matrix[k][index] = 1;
            }
            k++;
        }
    } 
    
    
    for(size_t i = 0; i < rows; i++)
    {
        for(size_t j = 0; j < cols; j++)
        {    
            cout << matrix[i][j] << " ";
        }
        
        cout << endl;
    } 
    

}


size_t UserDatabase::findUserIndex(string& username) const
{
    size_t index = 0;
    for (size_t i = 0; i < capacity(); i++) {
        if (_userTable[i] != NULL && _userTable[i] != _dummy) {  
            if (_userTable[i]->username == username) 
            {
                return index;
            }
            index++;
        }
        
        if (_userTable[i] == NULL || _userTable[i] == _dummy) continue;
        
    }
    return 0;  

}

/*Returns the distance between the user with the usernames username1 and username2, 
starting from the first one, using the BFS algorithm. 
You must stop searching as soon as the user with username2 is found. 
You must traverse users in the order they are added to the follow list of a user. 
If the user with the username username2 is not accessable when you start searching from 
the user with the username username1, you must return -1. 
You should print each user you visit if printPath=true. Throws a UserDoesNotExistException 
instead if either of the users does not exist.
*/

int UserDatabase::BFS(string username1, string username2, bool printPath)
{
    if (!userExists(username1)) throw UserDoesNotExistException(username1);
    if (!userExists(username2)) throw UserDoesNotExistException(username2);

    if (username1 == username2) {
        if (printPath) cout << username1 << endl;
        return 0;
    }

    vector<UserNode*> users;
    for (size_t i = 0; i < capacity(); i++) {
        if (_userTable[i] != NULL && _userTable[i] != _dummy) {
            users.push_back(_userTable[i]);
        }
    }

    vector<bool> visited(_size, false);
    queue<pair<string, int> > Q;

    size_t startIdx = getIndex(users, username1);
    visited[startIdx] = true;
    Q.push(make_pair(username1, 0));

    while (!Q.empty()) {
        pair<string, int> currentPair = Q.front();
        Q.pop();
        string current = currentPair.first;
        int dist = currentPair.second;

        if (printPath) cout << current << " ";

        if (current == username2) {
            if (printPath) cout << endl;
            return dist;
        }

        UserNode* node = getUser(current);
        for (size_t i = 0; i < node->follows.size(); i++) {
            string neighbor = node->follows[i];
            size_t neighborIdx = getIndex(users, neighbor);
            if (!visited[neighborIdx]) {
                visited[neighborIdx] = true;
                Q.push(make_pair(neighbor, dist + 1));
            }
        }
    }

    if (printPath) cout << endl;
    return -1;
}

size_t UserDatabase::getIndex(vector<UserNode*> vec, string& user) const
{
    for(size_t i = 0; i < vec.size(); i++)
    {
        if(vec[i]->username == user) return i;
    }
    
    return -1;
}


bool UserDatabase::findElement(vector<string> &vector, string element) const
{
    int size = vector.size();
    for(int i = 0; i < size; i++)
    {
        if(vector[i] == element) return true;
    }
    
    return false;
}

/* Returns the distance between the user with the usernames username1 and username2, 
starting from the first one, using the DFS algorithm. 
You must stop searching as soon as the user with username2 is found. 
You must traverse the users in the order in which they are added to the following list of a user. 
If user with the username username2 is not accessable when you start searching from the user with the username username1, 
you must return -1. You should print each user you visit if printPath=true. 
Throws a UserDoesNotExistException instead if either of the users does not exist.
 */
int UserDatabase::DFS(string username1, string username2, bool printPath)
{
    if (!userExists(username1)) throw UserDoesNotExistException(username1);
    if (!userExists(username2)) throw UserDoesNotExistException(username2);

    vector<UserNode*> users;
    for (size_t i = 0; i < capacity(); i++) {
        if (_userTable[i] != NULL && _userTable[i] != _dummy) {
            users.push_back(_userTable[i]);
        }
    }

    vector<bool> visited(_size, false);
    stack<pair<string, int> > S;
    S.push(make_pair(username1, 0));

    while (!S.empty()) {
        pair<string, int> currentPair = S.top();
        S.pop();
        string current = currentPair.first;
        int dist = currentPair.second;

        size_t currentIdx = getIndex(users, current);
        if (!visited[currentIdx]) {
            visited[currentIdx] = true;
            if (printPath) cout << current << " ";

            if (current == username2) {
                if (printPath) cout << endl;
                return dist;
            }

            UserNode* node = getUser(current);
            // Push neighbors in reverse order to process them in addition order due to stack
            for (int i = (int)node->follows.size() - 1; i >= 0; i--) {
                string neighbor = node->follows[i];
                size_t neighborIdx = getIndex(users, neighbor);
                if (!visited[neighborIdx]) {
                    S.push(make_pair(neighbor, dist + 1));
                }
            }
        }
    }

    if (printPath) cout << endl;
    return -1;
}
/*Return the average distance between two users when using the BFS algorithm. 
To obtain this, you should calculate the BFS distance between all users 
(not including the distance from a user to itself) and return their average, 
excluding the cases where there is no path between two users. */
double UserDatabase::averageBFS()
{
	vector<int> distances;
	vector<string> users;
	int pairs = 0;
	for(size_t i = 0; i < capacity(); i++)
	{
	    if(_userTable[i] != NULL && _userTable[i] != _dummy)
	        users.push_back(_userTable[i]->username);
	}
	
	
    for (size_t i = 0; i < users.size(); i++) 
    {
        for (size_t j = 0; j < users.size(); j++) 
        {   
            if(i != j)
            {
                int d = BFSwithoutprint(users[i], users[j]); 
                if (d != -1) 
                { 
                    distances.push_back(d);
                    pairs++;
                }
            }
        }
        
     
    }
    
    double total = 0;
	for(size_t i = 0; i < distances.size() ; i++)
	{
	    total+=distances[i];
	}
	
	if(total != 0) return total/pairs;
	else return 0;

	

	
	

}

int UserDatabase::BFSwithoutprint(string username1, string username2)
{
 
	
	bool exists1 = userExists(username1);
    bool exists2 = userExists(username2);
    if (!exists1) throw UserDoesNotExistException(username1);
    if (!exists2) throw UserDoesNotExistException(username2);

    vector<UserNode*> users;
    vector<bool> visited_users(_size, false);

    
    for (size_t i = 0; i < capacity(); i++) {
        if (_userTable[i] != NULL && _userTable[i] != _dummy) {
            users.push_back(_userTable[i]);
        }
    }

    int path = 0;
    queue<string> Q;
    visited_users[getIndex(users, username1)] = true;
    Q.push(username1);

    while (!Q.empty()) {
        int level_size = Q.size();  
        
        for (int i = 0; i < level_size; i++) {
            string current = Q.front();
            Q.pop();

           

          
            if (current == username2){
               
                return path;
            } 

            vector<string> follows = getUser(current)->follows;
            for (size_t i = 0; i < follows.size(); i++) {
                size_t index_of_user = getIndex(users, follows[i]);

                if (!visited_users[index_of_user]) {
                    visited_users[index_of_user] = true;
                    Q.push(follows[i]);
                }
            }
        }

        
        path++;
    }
 
    return -1;  // 
	
	
}
	
	


double UserDatabase::averageDFS()
{
    vector<int> distances;
	vector<string> users;
	int pairs = 0;
	for(size_t i = 0; i < capacity(); i++)
	{
	    if(_userTable[i] != NULL && _userTable[i] != _dummy)
	        users.push_back(_userTable[i]->username);
	}
	
	
    for (size_t i = 0; i < users.size(); i++) 
    {
        for (size_t j = 0; j < users.size(); j++) 
        {   
            if(i != j)
            {
                int d = DFSwithoutprint(users[i], users[j]); 
                if (d != -1) 
                { 
                    distances.push_back(d);
                    pairs++;
                }
            }
        }
        
     
    }
    
    double total = 0;
	for(size_t i = 0; i < distances.size() ; i++)
	{
	    total+=distances[i];
	}
	
	if(total != 0) return total/pairs;
	else return 0;

	
	
}

int UserDatabase::DFSwithoutprint(string username1, string username2)
{
    vector<bool> visited(_size, false);
	vector<UserNode*> users;
	for(size_t i = 0; i < capacity(); i++)
	{
	    if(_userTable[i] != NULL && _userTable[i] != _dummy)
	        users.push_back(_userTable[i]);
	}
	
	int path = 0;
	vector<string> S;
	S.push_back(username1);
	visited[getIndex(users, username1)] = true;
	
	
	while(!S.empty())
	{
	  string current = S.back();
	  
	  if (current == username2)
        {
            
            return path;
           
        }
	  
	  // check its neighboors visited
	  vector<string> follows = getUser(current)->follows;
	  bool hasUnvisited = false;
	  for(size_t i = 0; i < follows.size(); i++)
	  {
	      if(visited[getIndex(users,follows[i])] != true)
	      {
	          S.push_back(follows[i]);
	          visited[getIndex(users, follows[i])] = true;
	          hasUnvisited = true;
	          path++;
	          break;
	      }
	      
	      
	  }
	  
	  if(!hasUnvisited) 
	  {
	      S.pop_back();
	      path--; 
	    
	  }
	  
	 
	  
	    
	}

	return -1;
}
/*
Returns the list of users whose distance to both users with usernames username1 
and username2 is less than k, in the order of their location in the hash table. 
Throws a UserDoesNotExistException instead if either of the users does not exist. */
vector<string> UserDatabase::getSharedNeighbourhood(string username1, string username2, size_t k)
{
    	
	bool exists1 = userExists(username1);
    bool exists2 = userExists(username2);
    if (!exists1) throw UserDoesNotExistException(username1);
    if (!exists2) throw UserDoesNotExistException(username2);

    
    vector<string> users;
    for(size_t i = 0; i < capacity(); i++)
    {
        if(_userTable[i] == NULL || _userTable[i] == _dummy) continue;
        
        users.push_back(_userTable[i]->username);
    }
    
    vector<string> box;
    for(size_t i = 0; i < users.size(); i++)
    {
        if(BFSwithoutprint(username1, users[i]) != -1 && BFSwithoutprint(username1, users[i]) < k 
        && BFSwithoutprint(username2, users[i]) != -1 && BFSwithoutprint(username2, users[i]) <k)
        {
            box.push_back(users[i]);
        }
        
    }
    
    return box;
    
    
    
    
   

    
	
}

