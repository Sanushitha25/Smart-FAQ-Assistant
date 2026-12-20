# Smart FAQ Assistant

A mini project that answers common college questions typed in plain English.
The core program is written in **C++**. A browser prototype in HTML and JavaScript uses the same logic.

## Features
- Synonym mapping (fees and cost, timing and hours)
- Spelling mistake tolerance using edit distance
- Match percentage shown with every answer
- "Did you mean" reply for doubtful matches
- Unanswered questions saved to `unanswered.txt` (C++ version)

## Run the C++ program
```
g++ -std=c++17 SmartFAQ.cpp -o faq
./faq          # Windows: faq.exe
```
Type a question and press Enter. Type `exit` to quit.

## Run the web prototype
Open `index.html` in a browser, or use the Live Server extension in VS Code.

## Screenshots
![Console output](screenshots/Output_Screen.png)
![Web prototype](screenshots/Prototype_Screen.png)

## How it works
1. Clean the text and remove common words.
2. Map synonyms to keywords.
3. Compare with each stored question, allowing one-letter typos.
4. Score = 2 x matched keywords / (user keywords + stored keywords).
5. 50% or more: answer. 25% to 49%: "Did you mean". Below 25%: not known.

## Author
[Your Name], Kalinga Karnataka Institute of Technology
