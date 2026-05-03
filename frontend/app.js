const API_BASE = 'http://localhost:8080';

// State
let currentUser = JSON.parse(localStorage.getItem('user')) || null;
let currentView = 'dashboard';
let activeProblem = null;

// DOM
const authOverlay = document.getElementById('auth-overlay');
const appView = document.getElementById('app-view');
const authForm = document.getElementById('auth-form');
const navItems = document.querySelectorAll('.nav-item');
const views = document.querySelectorAll('.view');
const aiOutput = document.getElementById('ai-output');
const editor = document.getElementById('editor');

// Initialize
if (currentUser) {
    showApp();
}

// --- AUTH LOGIC ---
const tabLogin = document.getElementById('tab-login');
const tabRegister = document.getElementById('tab-register');
let authMode = 'login';

tabLogin.onclick = () => { authMode = 'login'; tabLogin.classList.add('active'); tabRegister.classList.remove('active'); };
tabRegister.onclick = () => { authMode = 'register'; tabRegister.classList.add('active'); tabLogin.classList.remove('active'); };

authForm.onsubmit = async (e) => {
    e.preventDefault();
    const username = document.getElementById('auth-username').value;
    const password = document.getElementById('auth-password').value;

    try {
        const endpoint = authMode === 'login' ? '/login' : '/register';
        const res = await fetch(`${API_BASE}${endpoint}`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ username, password })
        });

        if (!res.ok) throw new Error(await res.text());

        if (authMode === 'login') {
            currentUser = await res.json();
            localStorage.setItem('user', JSON.stringify(currentUser));
            showApp();
        } else {
            alert('Registered successfully! Please login.');
            authMode = 'login';
            tabLogin.click();
        }
    } catch (err) {
        alert('Auth failed: ' + err.message);
    }
};

function showApp() {
    authOverlay.style.display = 'none';
    appView.style.display = 'block';
    document.getElementById('display-username').textContent = currentUser.username;
    fetchDashboardData();
}

document.getElementById('logout-btn').onclick = () => {
    localStorage.removeItem('user');
    location.reload();
};

// --- NAVIGATION ---
navItems.forEach(item => {
    item.onclick = () => {
        const target = item.dataset.view;
        navItems.forEach(i => i.classList.remove('active'));
        item.classList.add('active');

        views.forEach(v => v.classList.remove('active'));
        document.getElementById(`view-${target}`).classList.add('active');

        // Always re-fetch data when switching tabs
        if (target === 'dashboard') fetchDashboardData();
        if (target === 'insights') fetchInsights();
        if (target === 'practice') fetchPracticeProblems();
        if (target === 'roadmap') fetchLearningPath();
    };
});

// --- DASHBOARD ---
async function fetchDashboardData() {
    try {
        const res = await fetch(`${API_BASE}/problems`, {
            headers: { 'User-ID': currentUser.id }
        });
        const problems = await res.json();

        const solved = problems.filter(p => p.status === 'Solved').length;
        const total = problems.length;  // total = solved + attempted
        const efficiency = total > 0 ? Math.round((solved / total) * 100) : 0;

        document.getElementById('stat-solved').textContent = solved;
        document.getElementById('stat-attempted').textContent = total;  // show total problems tried
        document.getElementById('stat-efficiency').textContent = `${efficiency}%`;

        const recentList = document.getElementById('recent-list');
        if (problems.length > 0) {
            recentList.innerHTML = problems.slice(-5).reverse().map(p => {
                const diffColor = p.difficulty === 'Easy' ? '#4ade80' : p.difficulty === 'Medium' ? '#fbbf24' : '#f87171';
                return `
                <div style="display: flex; justify-content: space-between; padding: 0.75rem 0; border-bottom: 1px solid var(--border);">
                    <span>${p.title}</span>
                    <span class="badge" style="color: ${diffColor}; font-weight: 600;">${p.difficulty}</span>
                </div>
            `;}).join('');
        } else {
            recentList.innerHTML = '<div style="padding: 1rem 0;">No recent activity. Start solving!</div>';
        }
    } catch (err) { console.error(err); }
}


// --- SOLVE & AI ---
const problemModal = document.getElementById('problem-modal');
document.getElementById('new-problem-btn').onclick = () => problemModal.style.display = 'flex';
document.getElementById('close-modal').onclick = () => problemModal.style.display = 'none';

document.getElementById('new-problem-form').onsubmit = async (e) => {
    e.preventDefault();
    const title = document.getElementById('p-title').value;
    const diff = document.getElementById('p-diff').value;
    const topic = document.getElementById('p-topic').value;

    const prob = {
        title,
        difficulty: diff,
        topics: [topic],
        status: 'Attempted',
        result: 'wrong'
    };

    try {
        const res = await fetch(`${API_BASE}/problems`, {
            method: 'POST',
            headers: { 'User-ID': currentUser.id, 'Content-Type': 'application/json' },
            body: JSON.stringify(prob)
        });
        if (res.ok) {
            activeProblem = prob;
            problemModal.style.display = 'none';
            aiOutput.innerHTML = `<div class="ai-msg">Active problem: <b>${title}</b>. Start coding to get help!</div>`;
        }
    } catch (err) { alert('Failed to create problem'); }
};

document.getElementById('btn-analyze').onclick = async () => {
    if (!activeProblem) return alert('Create or select a problem first!');
    aiOutput.innerHTML += `<div class="ai-msg">Analyzing code...</div>`;

    try {
        const res = await fetch(`${API_BASE}/ai/analyze`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ code: editor.value, title: activeProblem.title })
        });
        const data = await res.json();
        aiOutput.innerHTML += `<div class="ai-msg" style="border-color: var(--secondary)">${data.analysis}</div>`;
        aiOutput.scrollTop = aiOutput.scrollHeight;
    } catch (err) { console.error(err); }
};

// --- GET SOLUTION (fixed: Content-Type header added) ---
document.getElementById('btn-solution').onclick = async () => {
    if (!activeProblem) return alert('Create or select a problem first!');
    aiOutput.innerHTML += `<div class="ai-msg">Fetching solution...</div>`;

    try {
        const res = await fetch(`${API_BASE}/ai/solution`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ title: activeProblem.title })
        });
        if (!res.ok) throw new Error(`Server error ${res.status}`);
        const data = await res.json();
        aiOutput.innerHTML += `<div class="ai-msg" style="border-color: var(--accent)"><pre style="font-family: 'Fira Code'; white-space: pre-wrap;">${data.solution}</pre></div>`;
        aiOutput.scrollTop = aiOutput.scrollHeight;
    } catch (err) {
        console.error(err);
        aiOutput.innerHTML += `<div class="ai-msg" style="border-left-color: #f87171">Failed to fetch solution: ${err.message}</div>`;
        aiOutput.scrollTop = aiOutput.scrollHeight;
    }
};

let lastFeedback = null;

document.getElementById('btn-run').onclick = async () => {
    if (!activeProblem) return alert('Select a problem first!');
    aiOutput.innerHTML += `<div class="ai-msg" style="border-left-color: #fbbf24"><b>Running...</b></div>`;

    try {
        const res = await fetch(`${API_BASE}/ai/run`, {
            method: 'POST',
            headers: { 'Content-Type': 'application/json' },
            body: JSON.stringify({ code: editor.value, title: activeProblem.title })
        });
        const data = await res.json();
        lastFeedback = data.feedback;
        const color = data.success ? '#10b981' : '#f87171';
        aiOutput.innerHTML += `<div class="ai-msg" style="border-left-color: ${color}"><b>Status: ${data.status}</b><br>${data.feedback}</div>`;
        aiOutput.scrollTop = aiOutput.scrollHeight;
    } catch (err) { console.error(err); }
};

document.getElementById('btn-submit').onclick = async () => {
    if (!activeProblem) return alert('Select a problem first!');
    aiOutput.innerHTML += `<div class="ai-msg" style="border-left-color: #10b981"><b>Submitting...</b></div>`;

    try {
        const res = await fetch(`${API_BASE}/ai/submit`, {
            method: 'POST',
            headers: { 'User-ID': currentUser.id, 'Content-Type': 'application/json' },
            body: JSON.stringify({
                code: editor.value,
                title: activeProblem.title,
                difficulty: activeProblem.difficulty,
                topics: activeProblem.topics
            })
        });
        const data = await res.json();
        lastFeedback = data.feedback;
        const color = data.success ? '#10b981' : '#f87171';
        aiOutput.innerHTML += `<div class="ai-msg" style="border-left-color: ${color}"><b>Submission: ${data.status}</b><br>${data.feedback}</div>`;

        // Always refresh dashboard after submit (whether pass or fail)
        fetchDashboardData();
        if (data.success) {
            aiOutput.innerHTML += `<div class="ai-msg" style="border-color: var(--primary)">🎉 Problem solved! Dashboard updated.</div>`;
        }
        aiOutput.scrollTop = aiOutput.scrollHeight;
    } catch (err) { console.error(err); }
};


// --- PRACTICE ---
let allPracticeProblems = [];
async function fetchPracticeProblems() {
    const list = document.getElementById('practice-list');
    const filters = document.getElementById('topic-filters');
    list.innerHTML = 'Loading problems...';

    try {
        const res = await fetch(`${API_BASE}/practice`);
        allPracticeProblems = await res.json();

        const topics = ['All', ...new Set(allPracticeProblems.map(p => p.topic))];
        filters.innerHTML = topics.map(t => `<div class="filter-chip ${t === 'All' ? 'active' : ''}" onclick="filterPractice('${t}', this)">${t}</div>`).join('');

        renderPracticeList(allPracticeProblems);
    } catch (err) { list.innerHTML = 'Failed to load practice problems.'; }
}

function renderPracticeList(problems) {
    const list = document.getElementById('practice-list');
    list.innerHTML = problems.map(p => `
        <div class="practice-card">
            <div>
                <span class="topic-badge">${p.topic}</span>
                <h3 style="margin-bottom: 0.5rem;">${p.title}</h3>
                <p style="color: var(--text-muted); font-size: 0.9rem;">Difficulty: <span style="color: ${p.difficulty === 'Easy' ? '#4ade80' : p.difficulty === 'Medium' ? '#fbbf24' : '#f87171'}">${p.difficulty}</span></p>
            </div>
            <button class="btn secondary-btn" style="margin-top: 1rem; width: 100%;" onclick="startPracticeProblem('${p.title.replace(/'/g, "\\'")}', '${p.difficulty}', '${p.topic}')">Solve Now</button>
        </div>
    `).join('');
}

window.filterPractice = (topic, el) => {
    document.querySelectorAll('.filter-chip').forEach(c => c.classList.remove('active'));
    el.classList.add('active');
    const filtered = topic === 'All' ? allPracticeProblems : allPracticeProblems.filter(p => p.topic === topic);
    renderPracticeList(filtered);
};

window.startPracticeProblem = async (title, diff, topic) => {
    activeProblem = { title, difficulty: diff, topics: [topic], status: 'Attempted', result: 'wrong' };

    // Save the attempt to the backend so the dashboard updates
    try {
        await fetch(`${API_BASE}/problems`, {
            method: 'POST',
            headers: { 'User-ID': currentUser.id, 'Content-Type': 'application/json' },
            body: JSON.stringify(activeProblem)
        });
    } catch (err) { console.error('Failed to record attempt:', err); }

    document.querySelectorAll('.nav-item').forEach(i => i.classList.remove('active'));
    document.querySelector('[data-view="solve"]').classList.add('active');
    document.querySelectorAll('.view').forEach(v => v.classList.remove('active'));
    document.getElementById('view-solve').classList.add('active');
    aiOutput.innerHTML = `<div class="ai-msg">Active problem: <b>${title}</b>. Implement your solution below.</div>`;
    editor.value = "// Start coding...\n";
};

// --- ROADMAP (always re-fetches on tab switch) ---
async function fetchLearningPath() {
    const container = document.getElementById('roadmap-container');
    container.innerHTML = '<div style="color: var(--text-muted); padding: 1rem;">Generating your personalized roadmap...</div>';

    try {
        const res = await fetch(`${API_BASE}/learning-path`, {
            headers: { 'User-ID': currentUser.id }
        });
        if (!res.ok) throw new Error(`Server error ${res.status}`);
        const data = await res.json();

        const roadmap = data.roadmap || [];
        const summary = data.summary || {};

        if (!roadmap.length) {
            container.innerHTML = '<div style="color: var(--text-muted); padding: 1rem;">No roadmap available yet.</div>';
            return;
        }

        const statusInfo = {
            completed:   { label: '✅ Completed',    color: '#4ade80', border: '#4ade80' },
            in_progress: { label: '🔄 In Progress',  color: '#fbbf24', border: '#fbbf24' },
            not_started: { label: '⏳ Not Started',  color: 'var(--text-muted)', border: 'var(--border)' },
            locked:      { label: '🔒 Locked',       color: '#64748b', border: '#334155' },
            unlocked:    { label: '🏆 Unlocked!',    color: '#f59e0b', border: '#f59e0b' },
        };

        const diffColor = d => d === 'Easy' ? '#4ade80' : d === 'Medium' ? '#fbbf24' : '#f87171';

        let html = `
            <div style="background: var(--bg-card); border: 1px solid var(--border); border-radius: 1rem; padding: 1.25rem 1.5rem; margin-bottom: 2rem; display: flex; align-items: center; gap: 1rem;">
                <span style="font-size: 1.5rem;">🗺️</span>
                <div>
                    <p style="font-weight: 700; margin-bottom: 0.2rem;">${summary.message || 'Your Learning Roadmap'}</p>
                    <p style="color: var(--text-muted); font-size: 0.88rem;">Total solved: <b style="color: var(--primary)">${summary.totalSolved || 0}</b> problems
                    ${summary.weakTopics && summary.weakTopics.length ? ' · Weak areas: <b style="color:#f87171">' + summary.weakTopics.join(', ') + '</b>' : ''}</p>
                </div>
            </div>`;

        roadmap.forEach((step, idx) => {
            const si = statusInfo[step.status] || statusInfo.not_started;
            const pct = step.total > 0 ? Math.round((step.solved / step.total) * 100) : 0;
            const problemsHtml = (step.problems || []).map(p => `
                <span style="display:inline-flex; align-items:center; gap:0.4rem; background:rgba(0,0,0,0.2); border:1px solid var(--border); border-radius:2rem; padding:0.2rem 0.7rem; font-size:0.8rem; margin:0.2rem;">
                    ${p.title} <span style="color:${diffColor(p.diff)}; font-weight:700">${p.diff}</span>
                </span>`).join('');

            html += `
            <div class="roadmap-step" style="${step.weak ? 'opacity:1' : 'opacity:0.85'}">
                <div class="roadmap-card" style="border-color: ${si.border}; max-width: 700px;">
                    <div style="display:flex; justify-content:space-between; align-items:center; margin-bottom:0.75rem;">
                        <div style="display:flex; align-items:center; gap:0.6rem;">
                            <span style="font-size:1.4rem;">${step.icon || '📌'}</span>
                            <div>
                                <div class="roadmap-day">${step.week}</div>
                                <h3 style="margin:0; font-size:1.05rem;">${step.topic}
                                    ${step.weak ? '<span style="background:#f8717133; color:#f87171; font-size:0.72rem; padding:0.15rem 0.5rem; border-radius:2rem; font-weight:700; margin-left:0.5rem;">WEAK AREA</span>' : ''}
                                </h3>
                            </div>
                        </div>
                        <span style="color:${si.color}; font-size:0.85rem; font-weight:600; white-space:nowrap;">${si.label}</span>
                    </div>

                    ${step.total > 0 ? `
                    <div style="margin-bottom:0.75rem;">
                        <div style="display:flex; justify-content:space-between; font-size:0.8rem; color:var(--text-muted); margin-bottom:0.3rem;">
                            <span>Progress</span><span>${step.solved}/${step.total} problems</span>
                        </div>
                        <div style="background:rgba(255,255,255,0.05); border-radius:99px; height:6px; overflow:hidden;">
                            <div style="width:${pct}%; height:100%; background: linear-gradient(90deg, var(--primary), var(--secondary)); border-radius:99px; transition:width 0.5s;"></div>
                        </div>
                    </div>` : ''}

                    ${problemsHtml ? `<div style="display:flex; flex-wrap:wrap; gap:0.2rem; margin-top:0.5rem;">${problemsHtml}</div>` : ''}
                    ${step.status === 'locked' ? '<p style="color:var(--text-muted); font-size:0.85rem; margin-top:0.75rem;">🔒 Solve 10+ problems to unlock the Mock Contest!</p>' : ''}
                </div>
            </div>`;
        });

        container.innerHTML = html;
    } catch (err) {
        console.error(err);
        container.innerHTML = `<div style="color: #f87171; padding: 1rem;">Failed to generate roadmap: ${err.message}</div>`;
    }
}


// --- INSIGHTS (always re-fetches on tab switch) ---
async function fetchInsights() {
    const container = document.getElementById('insights-container');
    container.innerHTML = '<div style="color: var(--text-muted); padding: 1rem;">Analyzing your performance history...</div>';

    try {
        const res = await fetch(`${API_BASE}/insights`, {
            headers: { 'User-ID': currentUser.id }
        });
        if (!res.ok) throw new Error(`Server error ${res.status}`);
        const data = await res.json();

        const insights = data.humanReadableInsights || [];
        const recommendations = data.recommendations || [];

        container.innerHTML = `
            <div style="background: var(--bg-card); padding: 2rem; border-radius: 1rem; border: 1px solid var(--border); margin-bottom: 2rem;">
                <h3 style="color: var(--primary); margin-bottom: 1rem;">Key Insights</h3>
                ${insights.length > 0
                    ? `<ul style="padding-left: 1.5rem; line-height: 1.8;">${insights.map(i => `<li>${i}</li>`).join('')}</ul>`
                    : '<p style="color: var(--text-muted);">No insights yet. Solve more problems to unlock analysis!</p>'
                }
            </div>
            <div style="background: var(--bg-card); padding: 2rem; border-radius: 1rem; border: 1px solid var(--border);">
                <h3 style="color: var(--accent); margin-bottom: 1rem;">Recommendations</h3>
                ${recommendations.length > 0
                    ? `<ul style="padding-left: 1.5rem; line-height: 1.8;">${recommendations.map(r => `<li>${r}</li>`).join('')}</ul>`
                    : '<p style="color: var(--text-muted);">Complete more problems to receive personalized recommendations.</p>'
                }
            </div>
        `;
    } catch (err) {
        console.error(err);
        container.innerHTML = `<div style="color: #f87171; padding: 1rem;">Failed to load insights: ${err.message}</div>`;
    }
}

document.getElementById('refresh-insights').onclick = fetchInsights;
