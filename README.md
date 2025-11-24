# Career Guidance Chatbot (HTML/CSS/JS + C)

Contents:
- index.html — front-end page (uses script.js)
- styles.css — styling
- script.js — frontend logic and fallback bot
- bot.c — C chatbot (console mode + minimal CGI mode)
- README.md — this file

## Quickstart (console mode)
1. Compile the C chatbot:
   ```
   gcc -o bot bot.c
   ```
2. Run:
   ```
   ./bot
   ```
3. Type messages. Type `quit` to exit.

## Deploying as CGI (example)
1. Compile the C file with an output name `bot.cgi`:
   ```
   gcc -o bot.cgi bot.c
   ```
2. Copy `bot.cgi` to your webserver's `cgi-bin/` directory and make it executable:
   ```
   cp bot.cgi /usr/lib/cgi-bin/    # path varies by distro
   chmod +x /usr/lib/cgi-bin/bot.cgi
   ```
3. Open `index.html` from a webserver (not file://) so the frontend can POST to `/cgi-bin/bot.cgi`.
4. The front-end will attempt to POST `message=<your text>` and expects JSON `{"reply":"..."}`.

## Local development without a C backend
If you open `index.html` locally (file://) or the CGI is not reachable, the page will use a client-side JS fallback that mirrors the C logic.

## Notes
- The CGI implementation is minimal and intended for demo/learning only. Do not expose it publicly without input validation, rate limiting, and security hardening.
- Feel free to extend the bot logic (add NLP, integrate ML, or connect to a proper backend).
