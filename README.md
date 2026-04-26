# CS300-DSA-Binary-Search-Tree
A runtime analysis and working of binary search tree datastructure and algorithms 

## To my professor, thanks so much for making this course understandable. You have been a great help and I really appreciate it. I hope to see you in another course.


What was the problem you were solving in the projects for this course?

The main problem was building an advising assistance program for the computer science department at ABCU. Academic advisors needed a tool that could load course information from a file, display a full sorted list of courses, and let them look up any individual course to see its title and prerequisites. The program had to read a CSV file containing course numbers, course names, and prerequisite relationships, then store all of that in a data structure that could handle sorting and searching efficiently. In Project One the focus was on analyzing three different data structures and figuring out which one would be the best fit. In Project Two the focus shifted to actually building the working program in C++ using the data structure I chose.


How did you approach the problem? Consider why data structures are important to understand.

I started by writing pseudocode for all three data structures, the vector, the hash table, and the binary search tree. For each one I mapped out how the file loading would work, how searching would work, and how printing a sorted list would work. Then I did a runtime analysis comparing the Big O performance of each structure across those operations. Understanding data structures matters because the choice you make directly affects how fast your program runs and how cleanly your code comes together. A vector is simple but searching is slow. A hash table gives fast lookups but cannot print in sorted order on its own. The binary search tree ended up being the best balance because it keeps data sorted as you insert it, so printing in order is just a simple traversal and searching runs in log n time on average. Without understanding those tradeoffs I would have just picked whatever felt easiest and ended up with a program that either ran slowly or needed extra workarounds to meet the requirements.


How did you overcome any roadblocks you encountered while going through the activities or project?

One of the early challenges was handling the CSV file correctly. The input file had trailing commas on some lines which meant the parser had to be smart enough to ignore empty tokens instead of treating them as real data. I solved that by writing a trim function that strips whitespace and then skipping any token that comes back empty after trimming. Another roadblock was making sure prerequisite validation actually worked. The program does two passes over the file, one to collect all valid course numbers and a second to build the course objects and check that every listed prerequisite actually exists in the file. Getting that two pass approach right took some careful thinking but once it clicked the logic was straightforward. I also had to make sure the search was case insensitive so that typing csci400 in lowercase would still find CSCI400 in the tree, which I handled with a simple toUpper conversion before searching.


How has your work on this project expanded your approach to designing software and developing programs?

This project taught me to think about design before writing code. Writing pseudocode for three different data structures forced me to plan the entire program flow before touching C++. That made the actual coding phase much smoother because I already knew what functions I needed, what parameters they would take, and how they would connect. It also showed me the value of doing a runtime analysis up front. Instead of guessing which structure would work best I had actual Big O numbers to compare, and that gave me confidence in my choice. Going forward I plan to spend more time in the design phase on any project because it saves a lot of time and rework later.


How has your work on this project evolved the way you write programs that are maintainable, readable, and adaptable?

I paid a lot more attention to naming conventions and inline comments than I have in past projects. Every function has a clear name that describes what it does, and the comments explain the why behind the logic rather than just restating the code. I also structured the program so that the data structure logic lives in its own class separate from the file parsing and the menu loop. That separation means if I ever needed to swap the BST for a different data structure I could do it without rewriting the entire program. Writing the pseudocode first also helped with readability because the final C++ code follows the same structure and variable names as the pseudocode, making it easy for someone else to trace the logic back to the original design documents.
