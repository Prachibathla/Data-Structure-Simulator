const API_BASE = 'http://localhost:8080/api';

// --- Logging Utility ---
function logMessage(containerId, message, type = 'info') {
    const logContainer = document.getElementById(containerId);
    const div = document.createElement('div');
    div.className = `log-${type}`;
    const time = new Date().toLocaleTimeString();
    div.innerText = `[${time}] ${message}`;
    logContainer.prepend(div);
}

// ==========================================
// LRU Cache Logic
// ==========================================

async function fetchLruState() {
    try {
        const res = await fetch(`${API_BASE}/lru/state`);
        const data = await res.json();
        
        document.getElementById('lru-hits').innerText = data.hits;
        document.getElementById('lru-misses').innerText = data.misses;
        
        renderLruCache(data.state, data.capacity);
    } catch (e) {
        logMessage('lru-log', 'Failed to connect to backend', 'error');
    }
}

function renderLruCache(state, capacity) {
    const container = document.getElementById('lru-container');
    container.innerHTML = '';
    
    state.forEach((item, index) => {
        const block = document.createElement('div');
        block.className = 'cache-block';
        if (window.lastLruAction === item.key) {
            block.classList.add('hit');
            window.lastLruAction = null;
        }
        
        block.innerHTML = `
            <div class="cache-order">${index + 1}</div>
            <div class="cache-key">${item.key}</div>
            <div class="cache-val">${item.value}</div>
        `;
        container.appendChild(block);
    });

    for (let i = state.length; i < capacity; i++) {
        const empty = document.createElement('div');
        empty.className = 'cache-block';
        empty.style.background = 'rgba(0,0,0,0.1)';
        empty.style.borderColor = 'rgba(255,255,255,0.1)';
        empty.style.borderStyle = 'dashed';
        empty.innerHTML = `<div style="color:rgba(255,255,255,0.2)">Empty</div>`;
        container.appendChild(empty);
    }
}

async function lruInit() {
    const cap = document.getElementById('lru-cap').value || 5;
    try {
        await fetch(`${API_BASE}/lru/init`, {
            method: 'POST',
            body: JSON.stringify({ capacity: parseInt(cap) })
        });
        logMessage('lru-log', `Initialized cache with capacity ${cap}`, 'success');
        fetchLruState();
    } catch (e) {
        logMessage('lru-log', 'Error initializing', 'error');
    }
}

async function lruPut() {
    const key = document.getElementById('lru-key').value;
    const value = document.getElementById('lru-val').value;
    if (!key || !value) return;

    window.lastLruAction = key;

    try {
        await fetch(`${API_BASE}/lru/put`, {
            method: 'POST',
            body: JSON.stringify({ key, value })
        });
        logMessage('lru-log', `PUT key='${key}', value='${value}'`, 'info');
        fetchLruState();
    } catch (e) {
        logMessage('lru-log', 'Error executing PUT', 'error');
    }
}

async function lruGet() {
    const key = document.getElementById('lru-key').value;
    if (!key) return;

    try {
        const res = await fetch(`${API_BASE}/lru/get?key=${key}`);
        const data = await res.json();
        
        if (data.found) {
            window.lastLruAction = key;
            logMessage('lru-log', `GET key='${key}' -> HIT (${data.value})`, 'success');
        } else {
            logMessage('lru-log', `GET key='${key}' -> MISS`, 'error');
        }
        fetchLruState();
    } catch (e) {
        logMessage('lru-log', 'Error executing GET', 'error');
    }
}

// ==========================================
// Graph Logic using vis.js
// ==========================================

let network = null;
let graphNodes = new vis.DataSet([]);
let graphEdges = new vis.DataSet([]);

function initVisGraph() {
    const container = document.getElementById('graph-container');
    const data = { nodes: graphNodes, edges: graphEdges };
    const options = {
        nodes: {
            shape: 'circle',
            size: 20,
            font: { color: '#ffffff', size: 14, face: 'Inter' },
            color: {
                background: '#3b82f6',
                border: '#2563eb',
                highlight: { background: '#10b981', border: '#059669' }
            },
            shadow: true
        },
        edges: {
            width: 2,
            color: { color: '#94a3b8', highlight: '#10b981' },
            smooth: { type: 'continuous' }
        },
        physics: {
            enabled: true,
            barnesHut: { springLength: 100, springConstant: 0.04 }
        }
    };
    network = new vis.Network(container, data, options);
}

async function fetchGraphState() {
    try {
        const res = await fetch(`${API_BASE}/graph/state`);
        const data = await res.json();
        
        network.setOptions({
            edges: { arrows: data.directed ? 'to' : '' }
        });

        const existingNodes = graphNodes.getIds();
        const existingEdges = graphEdges.getIds();
        
        let newNodes = new Set();
        let edgeList = [];

        for (const [u, neighbors] of Object.entries(data.adjList)) {
            newNodes.add(u);
            neighbors.forEach(v => {
                newNodes.add(v);
                const edgeId = data.directed ? `${u}-${v}` : [u, v].sort().join('-');
                edgeList.push({ id: edgeId, from: u, to: v });
            });
        }

        existingNodes.forEach(id => {
            if (!newNodes.has(id)) graphNodes.remove(id);
        });

        newNodes.forEach(id => {
            if (!graphNodes.get(id)) graphNodes.add({ id, label: id });
        });

        existingEdges.forEach(id => graphEdges.remove(id));
        
        const uniqueEdges = [];
        const addedEdgeIds = new Set();
        edgeList.forEach(e => {
            if (!addedEdgeIds.has(e.id)) {
                addedEdgeIds.add(e.id);
                uniqueEdges.push(e);
            }
        });
        graphEdges.add(uniqueEdges);

    } catch (e) {
        logMessage('graph-log', 'Failed to connect to backend', 'error');
    }
}

async function graphInit() {
    const directed = document.getElementById('graph-directed').checked;
    try {
        await fetch(`${API_BASE}/graph/init`, {
            method: 'POST',
            body: JSON.stringify({ directed })
        });
        logMessage('graph-log', `Graph initialized (${directed ? 'Directed' : 'Undirected'})`, 'success');
        fetchGraphState();
    } catch (e) {
        logMessage('graph-log', 'Error initializing graph', 'error');
    }
}

async function graphAddEdge() {
    const u = document.getElementById('graph-u').value;
    const v = document.getElementById('graph-v').value;
    if (!u || !v) return;

    try {
        await fetch(`${API_BASE}/graph/add_edge`, {
            method: 'POST',
            body: JSON.stringify({ u, v })
        });
        logMessage('graph-log', `Added edge: ${u} -> ${v}`, 'info');
        fetchGraphState();
    } catch (e) {
        logMessage('graph-log', 'Error adding edge', 'error');
    }
}

async function graphBfs() {
    const start = document.getElementById('graph-start').value;
    if (!start) return;

    try {
        const res = await fetch(`${API_BASE}/graph/bfs?start=${start}`);
        const data = await res.json();
        
        if (data.order && data.order.length > 0) {
            logMessage('graph-log', `BFS from ${start}: ${data.order.join(' → ')}`, 'success');
            animateTraversal(data.order);
        } else {
            logMessage('graph-log', `Node ${start} not found or isolated.`, 'error');
        }
    } catch (e) {
        logMessage('graph-log', 'Error executing BFS', 'error');
    }
}

async function graphDfs() {
    const start = document.getElementById('graph-start').value;
    if (!start) return;

    try {
        const res = await fetch(`${API_BASE}/graph/dfs?start=${start}`);
        const data = await res.json();
        
        if (data.order && data.order.length > 0) {
            logMessage('graph-log', `DFS from ${start}: ${data.order.join(' → ')}`, 'success');
            animateTraversal(data.order);
        } else {
            logMessage('graph-log', `Node ${start} not found or isolated.`, 'error');
        }
    } catch (e) {
        logMessage('graph-log', 'Error executing DFS', 'error');
    }
}

function animateTraversal(order) {
    const updates = graphNodes.get().map(node => ({
        id: node.id, 
        color: { background: '#3b82f6', border: '#2563eb' }
    }));
    graphNodes.update(updates);

    let i = 0;
    const interval = setInterval(() => {
        if (i >= order.length) {
            clearInterval(interval);
            return;
        }
        const nodeId = order[i];
        graphNodes.update({
            id: nodeId,
            color: { background: '#f59e0b', border: '#b45309' }
        });
        i++;
    }, 600);
}

window.onload = () => {
    fetchLruState();
    initVisGraph();
    fetchGraphState();
};
