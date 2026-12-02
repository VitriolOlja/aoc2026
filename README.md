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
