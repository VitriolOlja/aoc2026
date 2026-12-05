# Advent of Code 2026


## Day 1

Finding ids of most/least common gizmos, contraptions and apparatuses.

Given the low range of numbers,
the solution uses a simple table that maps the id to \# occurences. 


Then a loop over the range of ids
finds the largest 3 numbers in this list. To solve part a. 

And for part b, we reverse the logic, but also make sure to not consider ids that we have never seen.

## Day 2

### Part a
For part a I visualised the problem as a graph, 
with edge weights being the distance required to travel.


### part b
I first loop over each color occurence, and save the number of occurences in a separate table. 
Then, the furthest we can move is always 6, to the next of the same color, and then 5 and so on. 
So we loop until there are no color instructions left, and we always try to pick the best color at each step.



## Day 5
The hardest part about today was parsing the input, and also I was not sure how to represent the functions properly in c 
without lambda functions. I mean i always could have hardcoded the functions, and solved the problem that way. But I kinda felt 
that would be against the rules. 

Anyways the solution after regex parsing, for part a is just bruteforcing every 3 button combination.

For part b, I do dfs, and recursively compute on every new value I encounter. 
