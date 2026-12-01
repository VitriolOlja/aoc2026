# Advent of Code 2026


## Day 1

Finding ids of most/least common gizmos, contraptions and apparatuses.

Given the low range of numbers,
the solution uses a simple table that maps the id to \# occurences. 


Then a loop over the range of ids
finds the largest 3 numbers in this list. To solve part a. 

And for part b, we reverse the logic, but also make sure to not consider ids that we have never seen.
