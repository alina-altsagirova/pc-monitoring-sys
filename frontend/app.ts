interface CpuMetrics {
    user: number;
    kernel: number;
    idle: number;
}

interface RamMetrics {
    total: number;
    used: number;
    free: number;
    cache: number;
    systime: number;
}

interface MonitorData {
    cpu?: CpuMetrics;
    ram?: RamMetrics;
}

class MonitoringApp {
    private ws!: WebSocket;
    private statusEl = document.getElementById('status')!;
    private cpuUser = document.getElementById('cpu-user')!;
    private cpuKernel = document.getElementById('cpu-kernel')!;
    private cpuIdle = document.getElementById('cpu-idle')!;
    private ramUsed = document.getElementById('ram-used')!;
    private ramFree = document.getElementById('ram-free')!;
    private ramCache = document.getElementById('ram-cache')!;
    private ramTotal = document.getElementById('ram-total')!;

    constructor() {
        this.connect();
    }

    private connect(): void {
        const protocol = window.location.protocol === 'https:' ? 'wss:' : 'ws:';
        const wsUrl = `${protocol}//${window.location.host}/ws`;
        
        this.ws = new WebSocket(wsUrl);

        this.ws.onopen = () => {
            this.statusEl.textContent = 'ONLINE';
            this.statusEl.className = 'status online';
        };

        this.ws.onclose = () => {
            this.statusEl.textContent = 'OFFLINE';
            this.statusEl.className = 'status offline';
            setTimeout(() => this.connect(), 2000);
        };

        this.ws.onmessage = (event: MessageEvent) => {
            try {
                const data: MonitorData = JSON.parse(event.data);
                this.updateDOM(data);
            } catch (e) {
                console.error('JSON FAIL:', e);
            }
        };
    }

    private updateDOM(data: MonitorData): void {
        if (data.cpu) {
            this.cpuUser.textContent = data.cpu.user.toFixed(1);
            this.cpuKernel.textContent = data.cpu.kernel.toFixed(1);
            this.cpuIdle.textContent = data.cpu.idle.toFixed(1);
        }
        if (data.ram) {
            this.ramUsed.textContent = data.ram.used.toString();
            this.ramFree.textContent = data.ram.free.toString();
            this.ramCache.textContent = data.ram.cache.toString();
            this.ramTotal.textContent = data.ram.total.toString();
        }
    }
}

window.addEventListener('DOMContentLoaded', () => new MonitoringApp());