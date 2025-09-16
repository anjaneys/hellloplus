document.getElementById('count_btn').addEventListener('click', async () => {
  const n = Number(document.getElementById('count_n').value);
  const out = document.getElementById('count_out');
  out.textContent = 'Loading...';
  try {
    const res = await fetch(`/api/fib/bycount/${encodeURIComponent(n)}`);
    const j = await res.json();
    if (!res.ok) out.textContent = JSON.stringify(j, null, 2);
    else out.textContent = j.sequence.join(', ');
  } catch (err) {
    out.textContent = String(err);
  }
});

document.getElementById('value_btn').addEventListener('click', async () => {
  const max = Number(document.getElementById('value_max').value);
  const out = document.getElementById('value_out');
  out.textContent = 'Loading...';
  try {
    const res = await fetch(`/api/fib/byvalue/${encodeURIComponent(max)}`);
    const j = await res.json();
    if (!res.ok) out.textContent = JSON.stringify(j, null, 2);
    else out.textContent = j.sequence.join(', ');
  } catch (err) {
    out.textContent = String(err);
  }
});
