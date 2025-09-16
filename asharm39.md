# Web Fib

Small Node.js + Express web app that returns Fibonacci sequences.

Features
- API: `/api/fib/bycount/:n` — returns first `n` Fibonacci numbers
- API: `/api/fib/byvalue/:max` — returns Fibonacci numbers <= `max`
- Simple static UI at `/` to call the APIs

Run locally
1. Open a terminal in the `web_fib` directory.
2. Install dependencies:

```powershell
npm install
```

3. Start the server:

```powershell
npm start
```

4. Open `http://localhost:3000` in your browser.

Notes
- JavaScript numbers are accurate up to `Number.MAX_SAFE_INTEGER` (~9e15). The server protects against generating larger values.
- This is a tiny demo — feel free to ask for enhancements (input validation, prettier UI, persistent storage, etc.).
