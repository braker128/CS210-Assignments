## Reflection Questions
1. The [] trap. `indexOf` uses `count` and `at`. Say someone changed it to `return index_[name]`;.
   What would your program do when a user types a name that is not in the network? Be specific
   about what happens to `index_`.

`indexOf` is const and `[]` is not const, so it doesn't even compile. Though, if it did, looking up a missing
name would insert it into `index_` with a value of 0 and would return 0 as well. Therefore, typos would add
new empty keys to `index_` rather than erroring that they aren't in the network, increasing its size and load factor.


2. Two shortest paths. Kai and Nia have two different shortest paths in the sample network.
   Which one does your program print? Explain why, using what you know about `addEdge` and
   BFS.

My program prints `Path: Kai -> Luz -> Milo -> Nia`. This is because addEdge places new friends at the front of their neighbor list 
and `FRIENDS Jade Kai` comes before `FRIENDS Kai Luz`, so because Luz is added last, Luz becomes first in Kai's neighbor list. BFS visits neighbors
in list order, so Luz queues first and reaches Milo first, setting `parent[Milo] = Luz`. When Jade gets to Milo, Milo already has
a distance, so Milo is skipped. Tracing parent back from Nia gives that printed path.


3. BFS or DFS. Why does degrees of separation use BFS and not DFS? Describe a network
   where DFS would print a longer path.

Degrees of separation uses BFS instead of DFS because BFS checks each level of friendship, always returning
the shortest path the first time it reaches someone. DFS follows each path as deeply as it can before going back,
so the first path could be a very long path to reach that person.

FRIENDS A D
FRIENDS A B
FRIENDS B C
FRIENDS C D

In this network, DFS's first path would go `A->B->C->D` even though A and D are friends and could directly go `A->D`.
BFS would find the `A->D` relationship on the first path as it checks all of A's friends before going deeper.


4. Big O. With V people and E friendships, what is the Big O of one call to `degreesOfSeparation`?
   Your `load` looks up two names in `index_` for every `FRIENDS` line. With P people and F friend-
   ships, what is the Big O of `load` on average? What would it be if every name landed in the
   same bucket?

The Big O of one call to `degreesOfSeparation` is O(V + E) because the name lookup is on average O(1) and the
dist and parent arrays are O(V). BFS visits each person once and checks friendships which is O(V + E) and
walking back parent is at most O(V).

With P people and F friendships, the Big O of `load` on average is O(F + P). A person insert is O(1) on average
and FRIENDS lines are two O(1) calls on average with addEdge too. If every name landed in the same bucket, every
person would be in it, so lookups or inserts would be O(P), making total costs O(P^2) for people and O(P * F) 
for friends. Load would total O(P^2 + P * F).


5. Double pointers. `adj_` is a `Node<int>**`. In PA2, `choices_` was a `Scene<T>**`. What is
   the same about them, and what is different? Why is `adj_` sized to `capacity_` and not to the
   number of friendships?   

They are pointer arrays and need cleanup on both the slots and the array for their destructors. In PA2, `choices_`
indexes held a pointer to one scene whereas in PA3, `adj_` is the head of a linked list of `Node<int>`'s, which holds
all of a person's friends. Slots can also be `nullptr` in which that person has no friends.
`adj_` is sized to `capacity_` rather than the number of friendships because each index of `adj_` holds an individual 
person's friends list and friendships add to those lists rather than creating new indexes.


6. Your network. Describe your network in two or three sentences. Run all three questions
   on it. What did the program tell you that you did not expect?

My network is a small fantasy village with villagers and a party of adventurers. Holly operates a hospital and sees the adventurers 
as well as Tom the cat. Eunji runs a small coffee shop and only knows a small few of the villagers.

Degrees of separation: Jerry and Wolf ended up 6 degrees apart from each other (Jerry -> Peanut -> Jelly -> Liam -> Holly -> Tom -> Wolf).
Friend suggestions: Jelly is suggested to be friends with Grayson and Holly (2 mutuals each) and with Jerry (1 mutual).
Friend groups: 2.
Group 1 (9): Jelly, Peanut, Wolf, Liam, Skyler, Grayson, Tom, Jerry, Holly
Group 2 (6): Thomas, Jamey, Melody, Tabby, Eunji, Sammy

I didn't expect that Jelly would have been suggested to be friends with Jerry; as I made the friends and connections,
I forgot that Jerry and Peanut were also friends. It also surprised me that there were 6 degrees of separation in a total group
of only 15 people.


### Hash Report

#### Sample Network:
Names: 17
Buckets: 29
Load factor: 0.586207
Bucket 2: ## Dani Ivan
Bucket 5: ## Ben Eli
Bucket 6: # Gus
Bucket 7: # Omar
Bucket 11: # Kai
Bucket 15: ## Hana Priya
Bucket 16: ### Fatima Jade Nia
Bucket 17: ## Ava Milo
Bucket 21: # Luz
Bucket 26: # Cruz
Bucket 27: # Quinn
Longest chain: 3
#### My Network:
Names: 15
Buckets: 29
Load factor: 0.517241
Bucket 0: # Skyler
Bucket 2: # Tabby
Bucket 5: # Holly
Bucket 7: # Liam
Bucket 8: ### Peanut Melody Grayson
Bucket 9: # Tom
Bucket 12: # Sammy
Bucket 14: # Thomas
Bucket 15: # Wolf
Bucket 18: # Eunji
Bucket 19: # Jelly
Bucket 21: # Jamey
Bucket 24: # Jerry
Longest chain: 3
#### Rehashing
It took 15 more names to rehash (30 total names). Before, the bucket count was 29 and the load factor was 1. After, the bucket count was 59 and the load factor was 0.508475.

At 29 names, the load factor reached a maximum of 1. Adding the 30th name would raise the load factor higher than its 
maximum, requiring the table to do rehashing. It then raised the bucket count from 29 to 59 and rehashed the names to new 
buckets, dropping the load factor to about 0.5, meaning the lookups will continue to average about O(1).