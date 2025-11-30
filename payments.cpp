<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>GMS • Module 5 — Payments & Subscriptions</title>
<style>
  :root{--bg:#061218;--card:#081a25;--accent:#7c5cff;--muted:#9fb}
  body{margin:0;font-family:Inter,Arial;background:linear-gradient(180deg,#04101a,#061218);color:#eaffff;padding:24px}
  .wrap{max-width:900px;margin:0 auto;display:grid;grid-template-columns:1fr;gap:14px}
  .card{background:linear-gradient(180deg,#072033,#041225);padding:16px;border-radius:12px}
  input,select,button{width:100%;padding:10px;border-radius:8px;border:1px solid rgba(255,255,255,0.04);background:transparent;color:inherit}
  .btn{background:linear-gradient(90deg,var(--accent),#06b6d4);border:none;padding:10px;border-radius:10px;cursor:pointer}
  table{width:100%;border-collapse:collapse;margin-top:10px}
  th,td{padding:8px;border-bottom:1px solid rgba(255,255,255,0.03)}
  small{color:var(--muted)}
</style>
</head>
<body>
  <div class="wrap">
    <div class="card">
      <h2>Payments & Subscriptions (Demo)</h2>
      <p><small class="muted">This is a simulated payment system — no real money involved.</small></p>

      <div style="display:grid;grid-template-columns:1fr 200px;gap:10px">
        <input id="pay_email" placeholder="Your registered email">
        <input id="amount" type="number" placeholder="Amount">
      </div>
      <div style="display:flex;gap:8px;margin-top:10px">
        <button id="btnPay" class="btn">Simulate Payment</button>
        <button id="btnAddFunds" style="background:transparent;border:1px solid rgba(255,255,255,0.04);padding:10px;border-radius:8px">Add 100 Demo</button>
      </div>

      <hr style="opacity:.05">
      <h3>Subscription Plans</h3>
      <div style="display:flex;gap:10px">
        <div style="flex:1;padding:10px;border-radius:8px;background:linear-gradient(180deg,rgba(255,255,255,0.02),transparent)">
          <strong>Free</strong><div class="muted">0 / month</div>
          <div style="margin-top:8px"><button onclick="subscribe('free')" class="btn" style="background:transparent;border:1px solid rgba(255,255,255,0.04);color:var(--muted)">Choose</button></div>
        </div>
        <div style="flex:1;padding:10px;border-radius:8px;background:linear-gradient(180deg,#2e2a5b,#1b1640)">
          <strong>Pro</strong><div class="muted">₹99 / month</div>
          <div style="margin-top:8px"><button onclick="subscribe('pro')" class="btn">Choose Pro</button></div>
        </div>
        <div style="flex:1;padding:10px;border-radius:8px;background:linear-gradient(180deg,#7c3aed,#06b6d4)">
          <strong>Elite</strong><div class="muted">₹249 / month</div>
          <div style="margin-top:8px"><button onclick="subscribe('elite')" class="btn">Choose Elite</button></div>
        </div>
      </div>

      <hr style="opacity:.05">
      <h3>Wallet & History</h3>
      <div id="walletArea"></div>
    </div>
  </div>

<script>
  function walletStore(){ return JSON.parse(localStorage.getItem('gms_wallet')||'{}') }
  function saveWallet(v){ localStorage.setItem('gms_wallet', JSON.stringify(v)) }
  function members(){ return JSON.parse(localStorage.getItem('gms_members')||'{}') }
  function saveMembers(v){ localStorage.setItem('gms_members', JSON.stringify(v)) }

  function render(){
    const w=walletStore(), m=members();
    const keys = Object.keys(w);
    if(keys.length===0){ $('walletArea').innerHTML = '<div class="muted">No wallets yet</div>'; return }
    $('walletArea').innerHTML = keys.map(e=>`<div style="padding:8px;border-radius:8px;background:rgba(255,255,255,0.02);margin-bottom:8px">
      <strong>${e}</strong> — balance: ${w[e].balance}
      <div style="font-size:13px;color:#9fb">Plan: ${m[e]?.plan || 'none'}</div>
      <details><summary style="margin-top:6px;color:#9fb">History</summary><pre style="white-space:pre-wrap;margin-top:6px">${JSON.stringify(w[e].history||[],null,2)}</pre></details>
    </div>`).join('');
  }

  const $ = id => document.getElementById(id);
  $('btnPay').addEventListener('click', ()=>{
    const email = $('pay_email').value.trim(); const amt = parseFloat($('amount').value);
    if(!email||!amt){ alert('Provide email and amount'); return }
    const w = walletStore(); if(!w[email]) w[email]={balance:0,history:[]};
    w[email].balance += amt; w[email].history.push({type:'credit',amount:amt,date:new Date().toISOString()});
    saveWallet(w); render(); alert('Payment simulated — wallet credited');
  });

  $('btnAddFunds').addEventListener('click', ()=>{
    const email = prompt('Enter demo email to add funds'); if(!email) return;
    const w = walletStore(); if(!w[email]) w[email]={balance:0,history:[]};
    w[email].balance += 100; w[email].history.push({type:'credit',amount:100,date:new Date().toISOString()});
    saveWallet(w); render(); alert('Added ₹100 demo to '+email);
  });

  function subscribe(plan){
    const email = prompt('Enter your email to subscribe'); if(!email) return;
    const price = plan==='free'?0: plan==='pro'?99:249;
    const w = walletStore(); if(!w[email]) w[email]={balance:0,history:[]};
    if(price>0 && w[email].balance < price){ alert('Insufficient wallet. Add funds first.'); return }
    if(price>0){ w[email].balance -= price; w[email].history.push({type:'subscription',plan,price,date:new Date().toISOString()}) }
    saveWallet(w);
    const m = members(); m[email] = {plan, since:new Date().toISOString()}; saveMembers(m);
    render(); alert('Subscribed ' + email + ' to ' + plan);
  }

  // expose for inline buttons
  window.subscribe = subscribe;
  // alias
  const el = document.createElement('div'); el.id='__tmp'; document.body.appendChild(el);
  render();
</script>
</body>
</html>