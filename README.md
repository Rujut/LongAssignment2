# Social Network Graph Assignment

## Overview
This project implements a small social network system in C++ using basic data structures:
- `Graph` with adjacency lists for user friendships
- A hash map for fast user lookup
- A BST for ordering friend suggestions by frequency
- An AVL-like structure for storing and outputting user posts

The main program accepts simple text commands to add users, create friendships, list friends, suggest friends, compute degrees of separation, and manage posts.

## Assignment Explanation
The goal of this assignment is to build a command-driven social network simulation with the following capabilities:
- Add new users
- Create bidirectional friendships between users
- List the friends of a user
- Suggest friend recommendations based on friends-of-friends
- Compute degrees of separation between two users
- Add and display user posts in time order

The project uses:
- `H1.hpp` for the `BST` and ordering of friend suggestions
- `H2.hpp` for a hash table mapping usernames to vertex indices
- `H3.hpp` for post storage using an AVL-style tree and a hash table for user posts
- `LA2.cpp` for the interactive command parser and graph operations

## Supported Commands
Use the following exact command formats when running the program.

### User and friendship commands
- `ADD_USER <username>`
  - Adds a new user to the network.
  - Example: `ADD_USER alice`
- `ADD_FRIEND <user1> <user2>`
  - Connects two existing users as friends.
  - Example: `ADD_FRIEND alice bob`
- `LIST_FRIENDS <username>`
  - Prints the sorted friend list of the specified user.
  - Example: `LIST_FRIENDS alice`
- `SUGGEST_FRIENDS <username> <N>`
  - Suggests up to `N` friend recommendations based on friends-of-friends.
  - Example: `SUGGEST_FRIENDS alice 3`
- `DEGREES_OF_SEPARATION <user1> <user2>`
  - Prints the shortest friendship distance between two users.
  - Example: `DEGREES_OF_SEPARATION alice carol`

### Post commands
- `ADD_POST <username> "<message>"`
  - Adds a post text for the given user. The message must be enclosed in double quotes.
  - Example: `ADD_POST alice "Hello world"`
- `OUTPUT_POSTS <username> <N>`
  - Prints up to the latest `N` posts for the user in newest-first order.
  - If `N` is `-1`, all posts are printed.
  - Example: `OUTPUT_POSTS alice 5`

### Exit
- `EXIT`
  - Terminates the program.

## How to Compile
From the project folder containing `LA2.cpp`, `H1.hpp`, `H2.hpp`, and `H3.hpp`, run:

```bash
cd /home/n-rujut-pavan-kumar/Documents/LongAssignment2
g++ -std=c++17 LA2.cpp -o LA2
```

If your compiler is older, `-std=c++14` should also work.

## How to Run
### Interactive mode
Run the compiled program and enter commands line by line:

```bash
./LA2
```

Then type commands like:

```text
ADD_USER alice
ADD_USER bob
ADD_FRIEND alice bob
LIST_FRIENDS alice
EXIT
```

### Batch mode using an input file
Create a file such as `commands.txt` and run:

```bash
./LA2 < commands.txt
```

## Test Cases
These test cases cover the supported commands and expected behaviors.

### 1. Add users and friendships
Input:
```text
ADD_USER alice
ADD_USER bob
ADD_USER carol
ADD_FRIEND alice bob
ADD_FRIEND bob carol
LIST_FRIENDS bob
EXIT
```
Expected output:
```text
alice carol 
```

### 2. List friends for a user with none
Input:
```text
ADD_USER dave
LIST_FRIENDS dave
EXIT
```
Expected output:
```text
NO FRIENDS
```

### 3. Suggest friends via friends-of-friends
Input:
```text
ADD_USER alice
ADD_USER bob
ADD_USER carol
ADD_USER dave
ADD_FRIEND alice bob
ADD_FRIEND bob carol
ADD_FRIEND carol dave
SUGGEST_FRIENDS alice 2
EXIT
```
Expected output:
```text
carol 
```

### 4. Degrees of separation
Input:
```text
ADD_USER alice
ADD_USER bob
ADD_USER carol
ADD_FRIEND alice bob
ADD_FRIEND bob carol
DEGREES_OF_SEPARATION alice carol
EXIT
```
Expected output:
```text
2
```

### 5. Add and output posts
Input:
```text
ADD_USER alice
ADD_POST alice "Hello world"
ADD_POST alice "Second post"
OUTPUT_POSTS alice -1
EXIT
```
Expected output:
```text
Second post
Hello world
```

### 6. Missing user error handling
Input:
```text
ADD_FRIEND alice bob
LIST_FRIENDS alice
ADD_POST alice "Hi"
OUTPUT_POSTS alice 1
EXIT
```
Expected output:
```text
EITHER OF GIVEN USER IS MISSING
USER DOESN'T EXIST 
USER DOESN'T EXIST
```

## Notes and Limitations
- Usernames are converted to lowercase internally, so `Alice` and `alice` are treated as the same user.
- Friend suggestion order is based on frequency of mutual connections and then by name order.
- `ADD_POST` requires the message to be wrapped in double quotes.
- The program does not currently expose commands for deleting friendships or deleting users from the CLI, even though those operations exist in the `Graph` class.
- The `OUTPUT_POSTS` command will print all posts when `N` is `-1` or when `N` exceeds the number of available posts.

## Recommended Command Sequence
A good sequence to verify behavior quickly:

```text
ADD_USER alice
ADD_USER bob
ADD_USER carol
ADD_FRIEND alice bob
ADD_FRIEND bob carol
LIST_FRIENDS bob
SUGGEST_FRIENDS alice 1
DEGREES_OF_SEPARATION alice carol
ADD_POST alice "First post"
ADD_POST alice "Second post"
OUTPUT_POSTS alice 2
EXIT
```
