// Frontend: sends message to C CGI if available, otherwise uses fallback JS logic.
// The frontend expects the CGI to return JSON: { "reply": "..." }

const chatEl = document.getElementById('chat');
const form = document.getElementById('chatForm');
const msgInput = document.getElementById('message');

function appendMessage(text, who='you'){
  const div = document.createElement('div');
  div.className = 'msg ' + (who==='me' ? 'me' : 'you');
  div.textContent = text;
  chatEl.appendChild(div);
  chatEl.scrollTop = chatEl.scrollHeight;
}

// Simple local JS fallback bot (mirrors the C logic)
function localBotReply(message){
  message = message.toLowerCase();
  if(/internship|intern|internships/.test(message)){
    return "To land internships: build 2-3 strong projects, put them on GitHub, write a clear README, apply early, tailor your resume, and network. I can suggest project ideas if you want.";
  }
  if(/resume|cv|cover/.test(message)){
    return "Resume tips: keep it 1 page (for undergrads), start with contact + one-line headline, list 3-5 strong projects, show metrics, and add a skills section. Want a resume template?";
  }
  if(/skills|learn|languages|stack/.test(message)){
    return "Focus on fundamentals first: data structures & algorithms, a language (C/C++/Python/JS), and one domain (web, embedded, security). Practice via projects and contests.";
  }
  if(/branch|major|degree/.test(message)){
    return "Choosing a branch: pick something you enjoy and can build projects in. CS and related fields are broad — try small projects in multiple areas to find what clicks.";
  }
  if(/interview|placement|prep/.test(message)){
    return "Interview prep: practice DSA for 3-4 months, do mock interviews, build 2 projects you can speak confidently about, and prepare STAR stories for behavioral rounds.";
  }
  if(/projects|idea|portfolio/.test(message)){
    return "Project ideas: 1) Personal portfolio + blog (deploy), 2) Simple full‑stack CRUD app, 3) Tool that automates something repetitive for students. I can generate specifics.";
  }
  if(/help|hello|hi/.test(message)){
    return "Hi! I'm the Career Guidance Bot. Ask me about internships, resumes, skills, branches, or interview prep.";
  }
  return "I can help with internships, resumes, skills, project ideas, and interview prep. Give me a topic or ask a specific question.";
}

// Send user message and obtain reply (attempt C backend then fallback)
async function sendMessage(){
  const text = msgInput.value.trim();
  if(!text) return false;
  appendMessage(text, 'me');
  msgInput.value = '';
  appendMessage('...', 'you'); // loading placeholder

  // Try C CGI backend (assumes deployed at /cgi-bin/bot.cgi)
  try{
    const resp = await fetch('/cgi-bin/bot.cgi', {
      method: 'POST',
      headers: { 'Content-Type': 'application/x-www-form-urlencoded' },
      body: new URLSearchParams({ message: text })
    , mode: 'same-origin' });
    if(resp.ok){
      const data = await resp.json();
      // replace last '...' message
      const last = chatEl.querySelectorAll('.msg.you');
      last[last.length-1].textContent = data.reply || "Sorry, no reply.";
      return false;
    } else {
      throw new Error('bad response');
    }
  }catch(e){
    // fallback to local JS bot
    const last = chatEl.querySelectorAll('.msg.you');
    last[last.length-1].textContent = localBotReply(text);
    return false;
  }
}

// keyboard submit
msgInput.addEventListener('keydown', (e)=>{
  if(e.key==='Enter' && !e.shiftKey){
    e.preventDefault();
    sendMessage();
  }
});
