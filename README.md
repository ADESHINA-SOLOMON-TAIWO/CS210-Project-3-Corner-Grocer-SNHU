<div align="justify">
  
# CS210-Project-3-Corner-Grocer-SNHU
C++ console application for Corner Grocer item frequency tracking.

## Corner Grocer Item-Tracking Program

## Summarize the project and what problem it was solving.
This project is a modular C++ console application built for Corner Grocer to analyze daily produce purchase records. The store needed a way to track how often individual items were purchased so management could optimize the layout of the produce section. The program reads transaction records from an input text file, automatically generates a backup frequency file (`frequency.dat`) at startup, and provides an interactive menu to search for a specific item's purchase count, display a formatted numeric frequency table, or view a text-based histogram.

## What did you do particularly well?
I designed the application around clean object-oriented encapsulation by separating the program into `GroceryTracker.h`, `GroceryTracker.cpp`, and `main.cpp`. Keeping the `std::map<std::string, int>` data structure and file paths private protected the underlying inventory counts from unintended modification. I also focused heavily on user experience and defensive programming normalizing capitalization and whitespace during lookups so searches like `"spinach"` match `"Spinach"`, and validating menu input so invalid strings or partial numbers never break the input stream.

## Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?
Right now, the input and backup file paths are hardcoded constants in `main.cpp`. Allowing users to pass custom file paths via command-line arguments or a configuration file would make the tool more flexible for multi-day or multi-store reporting. From a security and reliability standpoint, I could add stricter file-size and character-validation checks before parsing untrusted input files, and switch to `std::unordered_map` if the dataset ever scaled to millions of records where $O(1)$ average lookup speed matters more than alphabetical sorting.

## Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?
The trickiest part was handling edge cases in console input validation specifically preventing mixed entries like `"2abc"` or blank lines from causing infinite loops or misbehaving with `std::cin`. I overcame this by reading full lines with `std::getline()` and parsing them with `std::stoi()` inside a `try/catch` block while verifying that the entire string was consumed. Going forward, I am keeping the Google C++ Style Guide, official C++ reference documentation, Visual Studio's local debugger, and zyBooks as core parts of my development toolkit.

## What skills from this project will be particularly transferable to other projects or course work?
Breaking a problem into pseudocode before writing a single line of C++, separating class interfaces from implementations, working with file I/O streams, and choosing the right STL container (`std::map`) for the job are all directly transferable to upcoming computer science courses and real-world software development. Stress-testing edge cases like zero-count lookups using `map::find()` instead of the bracket operator also reinforced habits that prevent subtle bugs in larger systems.

## How did you make this program maintainable, readable, and adaptable?
I followed consistent naming conventions (such as `m_` prefixes for private member variables and descriptive function names), kept functions focused on single responsibilities, and used `<iomanip>` to keep console reports cleanly aligned. Because the data logic inside `GroceryTracker` is completely decoupled from the console menu in `main.cpp`, adding a new report format or swapping the console interface for a GUI later would require minimal changes to the core class.

</div>
