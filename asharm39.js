const express = require('express');
const path = require('path');
const app = express();
const port = process.env.PORT || 3000;

app.use(express.json());
app.use(express.static(path.join(__dirname, 'public')));

function fibFirstN(n) {
  const out = [];
  if (n <= 0) return out;
  out.push(0);
  if (n === 1) return out;
  out.push(1);
  for (let i = 2; i < n; ++i) {
    const a = out[i-2];
    const b = out[i-1];
    // JavaScript numbers are safe up to Number.MAX_SAFE_INTEGER
    if (a + b > Number.MAX_SAFE_INTEGER) break;
    out.push(a + b);
  }
  return out;
}

function fibUpToValue(maxVal) {
  const out = [0];
  if (maxVal === 0) return out;
  out.push(1);
  while (true) {
    const a = out[out.length - 2];
    const b = out[out.length - 1];
    const nxt = a + b;
    if (nxt > maxVal || nxt > Number.MAX_SAFE_INTEGER) break;
    out.push(nxt);
  }
  return out;
}

app.get('/api/fib/bycount/:n', (req, res) => {
  const n = parseInt(req.params.n, 10) || 0;
  if (n < 0) return res.status(400).json({ error: 'n must be non-negative' });
  res.json({ method: 'bycount', n, sequence: fibFirstN(n) });
});

app.get('/api/fib/byvalue/:max', (req, res) => {
  const max = Number(req.params.max);
  if (!Number.isFinite(max) || max < 0) return res.status(400).json({ error: 'max must be a non-negative number' });
  res.json({ method: 'byvalue', max, sequence: fibUpToValue(max) });
});

app.listen(port, () => {
  console.log(`web-fib listening at http://localhost:${port}`);
});
