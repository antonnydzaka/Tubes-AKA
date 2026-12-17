<!DOCTYPE html>
<html lang="id">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Benchmark Fibonacci Retracement Saham - Tubes AKA</title>
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    <style>
        * { box-sizing: border-box; font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif; }
        body { margin: 0; background: #f1f5f9; color: #1e293b; }
        header { background: #0f172a; color: white; padding: 20px 32px; }
        header h1 { margin: 0; font-size: 20px; }
        header p { margin: 4px 0 0; font-size: 13px; color: #cbd5e1; }
        .layout { display: grid; grid-template-columns: 320px 1fr; gap: 24px; max-width: 1300px; margin: 24px auto; padding: 0 20px; }
        .panel { background: white; padding: 20px; border-radius: 10px; box-shadow: 0 2px 10px rgba(0,0,0,0.06); }
        .panel h2 { margin-top: 0; font-size: 16px; border-bottom: 1px solid #e2e8f0; padding-bottom: 10px; }
        label { display: block; font-size: 13px; font-weight: 600; margin-top: 14px; margin-bottom: 6px; }
        input, select { width: 100%; padding: 9px 10px; border: 1px solid #cbd5e1; border-radius: 6px; font-size: 14px; }
        button { width: 100%; padding: 11px; margin-top: 14px; border: none; border-radius: 6px; font-size: 14px; font-weight: 600; cursor: pointer; transition: 0.2s; }
        .btn-primary { background: #2563eb; color: white; }
        .btn-primary:hover { background: #1d4ed8; }
        .btn-secondary { background: #059669; color: white; }
        .btn-secondary:hover { background: #047857; }
        .btn-reset { background: #e2e8f0; color: #334155; }
        .btn-reset:hover { background: #cbd5e1; }
        .help-text { display: block; margin-top: 7px; color: #64748b; font-size: 12px; line-height: 1.5; }
        .grid-2 { display: grid; grid-template-columns: 1fr 1fr; gap: 20px; margin-bottom: 20px; }
        table { width: 100%; border-collapse: collapse; font-size: 13px; }
        th, td { border: 1px solid #e2e8f0; padding: 8px 10px; text-align: center; }
        th { background: #f8fafc; font-weight: 600; color: #334155; }
        .chart-wrapper { position: relative; height: 340px; width: 100%; }
        .badge { display: inline-block; padding: 3px 8px; border-radius: 4px; font-size: 12px; background: #dbeafe; color: #1e40af; }
        #status { min-height: 1.5em; color: #475569; font-size: 13px; }
        @media (max-width: 800px) {
            .layout { grid-template-columns: 1fr; }
            .grid-2 { grid-template-columns: 1fr; }
        }
    </style>
</head>
<body>
<header>
    <h1>Analisis Kompleksitas Algoritma: Fibonacci Retracement Saham</h1>
    <p>Perbandingan Efisiensi Algoritma Iteratif vs Rekursif pada Data Historis Saham (Kaggle / Yahoo Finance)</p>
</header>

<main class="layout">
    <section class="panel">
        <h2>Pengaturan Pencarian & Pengujian</h2>

        <label for="stockSelect">1. Pilih Saham / Dataset Historis</label>
        <select id="stockSelect" onchange="ubahPilihanSaham()"></select>
        <small id="datasetStatus" class="help-text">Memuat daftar dataset saham...</small>

        <label for="inputSize">2. Jumlah Hari Data Historis (n)</label>
        <input type="number" id="inputSize" min="1" value="1000">
        <small id="maxRowsHint" class="help-text">Rentang input: 1 hingga maksimal baris dataset.</small>

        <label for="algoSelect">3. Pilih Algoritma</label>
        <select id="algoSelect" onchange="ubahPilihanAlgoritma()">
            <option value="keduanya">Bandingkan Iteratif & Rekursif</option>
            <option value="iteratif">Iteratif saja - O(n)</option>
            <option value="rekursif">Rekursif saja - O(n)</option>
        </select>
        <small class="help-text">Mengubah algoritma akan otomatis me-reset dan menggambar ulang grafik sesuai pilihan baru.</small>

        <button class="btn-primary" onclick="jalankanTunggal()">Hitung & Uji Ukuran n</button>
        <button class="btn-secondary" onclick="jalankanBenchmark()">Benchmark Multi-n Otomatis</button>
        <button class="btn-reset" onclick="resetHasil()">Reset Tabel & Grafik</button>
        <p id="status" role="status" aria-live="polite"></p>
    </section>

    <section>
        <div class="grid-2">
            <div class="panel">
                <h2>Level Fibonacci Retracement <span id="activeStockBadge" class="badge">-</span></h2>
                <table>
                    <thead>
                        <tr><th>Level Rasio</th><th>Harga Target ($)</th></tr>
                    </thead>
                    <tbody id="fibTableBody">
                        <tr><td>0.0% (Swing High)</td><td>-</td></tr>
                        <tr><td>23.6%</td><td>-</td></tr>
                        <tr><td>38.2%</td><td>-</td></tr>
                        <tr><td>50.0%</td><td>-</td></tr>
                        <tr><td>61.8% (Golden Ratio)</td><td>-</td></tr>
                        <tr><td>78.6%</td><td>-</td></tr>
                        <tr><td>100.0% (Swing Low)</td><td>-</td></tr>
                    </tbody>
                </table>
                <small id="dateRangeInfo" class="help-text"></small>
            </div>

            <div class="panel">
                <h2>Perbandingan Running Time</h2>
                <div style="max-height: 290px; overflow-y: auto;">
                    <table>
                        <thead>
                            <tr>
                                <th>Input (n hari)</th>
                                <th>Iteratif (&micro;s)</th>
                                <th>Rekursif (&micro;s)</th>
                            </tr>
                        </thead>
                        <tbody id="timeTableBody">
                            <tr><td colspan="3" style="color:#64748b;">Klik tombol di kiri untuk memulai pengujian</td></tr>
                        </tbody>
                    </table>
                </div>
            </div>
        </div>

        <div class="panel">
            <h2>Grafik Perbandingan Running Time (Iteratif vs Rekursif)</h2>
            <div class="chart-wrapper">
                <canvas id="runtimeChart"></canvas>
            </div>
        </div>
    </section>
</main>

<script>
    let riwayatUji = [];
    let daftarDataset = [];
    let modeTerakhir = null; // Menyimpan mode pengujian terakhir ('tunggal' atau 'benchmark')

    const runtimeChart = new Chart(document.getElementById('runtimeChart').getContext('2d'), {
        type: 'line',
        data: {
            labels: [],
            datasets: [
                {
                    label: 'Algoritma Iteratif O(n) [µs]',
                    data: [],
                    borderColor: '#2563eb',
                    backgroundColor: 'rgba(37, 99, 235, 0.15)',
                    borderWidth: 2.5,
                    tension: 0.15,
                    spanGaps: true
                },
                {
                    label: 'Algoritma Rekursif O(n) [µs]',
                    data: [],
                    borderColor: '#dc2626',
                    backgroundColor: 'rgba(220, 38, 38, 0.15)',
                    borderWidth: 2.5,
                    tension: 0.15,
                    spanGaps: true
                }
            ]
        },
        options: {
            responsive: true,
            maintainAspectRatio: false,
            scales: {
                x: { title: { display: true, text: 'Ukuran Masukan n (Jumlah Hari Perdagangan)' } },
                y: { title: { display: true, text: 'Running Time (Mikrodetik / µs)' }, beginAtZero: true }
            }
        }
    });

    async function muatDaftarDataset() {
        const status = document.getElementById('datasetStatus');
        try {
            const response = await fetch('/api/datasets');
            const data = await response.json();
            daftarDataset = data;

            const select = document.getElementById('stockSelect');
            select.innerHTML = data.map(d =>
                `<option value="${d.id}">${d.name} (${d.rows.toLocaleString()} hari)</option>`
            ).join('');

            ubahPilihanSaham();
            status.textContent = `${data.length} dataset saham siap diuji.`;
        } catch (error) {
            status.textContent = `Gagal memuat daftar dataset: ${error.message}`;
        }
    }

    function ubahPilihanSaham() {
        const selectedId = document.getElementById('stockSelect').value;
        const found = daftarDataset.find(d => d.id === selectedId);
        if (found) {
            const inputSize = document.getElementById('inputSize');
            inputSize.max = found.rows;
            if (parseInt(inputSize.value, 10) > found.rows) {
                inputSize.value = found.rows;
            }
            document.getElementById('maxRowsHint').textContent =
                `Maksimal data untuk ${found.name}: ${found.rows.toLocaleString()} hari.`;
            resetHasil();
        }
    }

    async function ubahPilihanAlgoritma() {
        const modeSebelumnya = modeTerakhir;
        const daftarUkuranSebelumnya = riwayatUji.map(item => item.n);

        // Reset tabel & grafik terlebih dahulu
        resetHasil(false);

        // Jika sebelumnya sudah ada pengujian, langsung jalankan ulang agar grafik muncul kembali
        if (modeSebelumnya === 'benchmark') {
            await jalankanBenchmark();
        } else if (modeSebelumnya === 'tunggal' && daftarUkuranSebelumnya.length > 0) {
            const algo = document.getElementById('algoSelect').value;
            try {
                for (const n of daftarUkuranSebelumnya) {
                    const data = await panggilBackendCpp(n, algo);
                    perbaruiTampilan(data);
                }
                modeTerakhir = 'tunggal';
                document.getElementById('status').textContent = 'Grafik diperbarui sesuai algoritma yang dipilih.';
            } catch (error) {
                document.getElementById('status').textContent = error.message;
            }
        }
    }

    async function panggilBackendCpp(n, algo) {
        const datasetId = document.getElementById('stockSelect').value;
        const params = new URLSearchParams({ dataset: datasetId, n, algo });
        const response = await fetch(`/api/calculate?${params.toString()}`);
        const data = await response.json();
        if (!response.ok || data.error) throw new Error(data.error || `HTTP ${response.status}`);
        return data;
    }

    function perbaruiTampilan(data) {
        const algo = document.getElementById('algoSelect').value;
        document.getElementById('activeStockBadge').textContent = data.stockName;
        document.getElementById('dateRangeInfo').textContent =
            `Rentang evaluasi: ${data.startDate} s.d. ${data.endDate} (${data.n.toLocaleString()} hari)`;

        const fibRows = [
            ['0.0% (Swing High)', data.fib.level_0],
            ['23.6%', data.fib.level_236],
            ['38.2%', data.fib.level_382],
            ['50.0%', data.fib.level_500],
            ['61.8% (Golden Ratio)', data.fib.level_618],
            ['78.6%', data.fib.level_786],
            ['100.0% (Swing Low)', data.fib.level_100]
        ];
        document.getElementById('fibTableBody').innerHTML = fibRows
            .map(r => `<tr><td>${r[0]}</td><td>${Number(r[1]).toFixed(2)}</td></tr>`)
            .join('');

        const idx = riwayatUji.findIndex(item => item.n === data.n);
        if (idx >= 0) riwayatUji[idx] = data;
        else riwayatUji.push(data);
        riwayatUji.sort((a, b) => a.n - b.n);

        document.getElementById('timeTableBody').innerHTML = riwayatUji
            .map(item => `<tr>
                <td>${item.n.toLocaleString()}</td>
                <td>${item.iteratifUs !== null ? item.iteratifUs.toFixed(2) : '-'}</td>
                <td>${item.rekursifUs !== null ? item.rekursifUs.toFixed(2) : '-'}</td>
            </tr>`)
            .join('');

        runtimeChart.data.labels = riwayatUji.map(item => item.n);
        runtimeChart.data.datasets[0].data = riwayatUji.map(item => item.iteratifUs);
        runtimeChart.data.datasets[1].data = riwayatUji.map(item => item.rekursifUs);
        runtimeChart.data.datasets[0].hidden = (algo === 'rekursif');
        runtimeChart.data.datasets[1].hidden = (algo === 'iteratif');
        runtimeChart.update();
    }

    async function jalankanTunggal() {
        const n = parseInt(document.getElementById('inputSize').value, 10);
        const algo = document.getElementById('algoSelect').value;
        try {
            const data = await panggilBackendCpp(n, algo);
            modeTerakhir = 'tunggal';
            perbaruiTampilan(data);
            document.getElementById('status').textContent = 'Perhitungan selesai.';
        } catch (error) {
            document.getElementById('status').textContent = error.message;
        }
    }

    async function jalankanBenchmark() {
        const algo = document.getElementById('algoSelect').value;
        const selectedId = document.getElementById('stockSelect').value;
        const found = daftarDataset.find(d => d.id === selectedId);
        const maxRows = found ? found.rows : 5000;

        resetHasil(false);
        modeTerakhir = 'benchmark';

        const ukuranUji = [10, 50, 100, 250, 500, 1000, 2500, 5000, maxRows]
            .filter((n, index, list) => n > 0 && n <= maxRows && list.indexOf(n) === index);
        try {
            for (const n of ukuranUji) {
                const data = await panggilBackendCpp(n, algo);
                perbaruiTampilan(data);
            }
            document.getElementById('status').textContent = 'Benchmark multi-ukuran selesai.';
        } catch (error) {
            document.getElementById('status').textContent = error.message;
        }
    }

    function resetHasil(hapusMode = true) {
        riwayatUji = [];
        if (hapusMode) modeTerakhir = null;
        document.getElementById('timeTableBody').innerHTML =
            '<tr><td colspan="3" style="color:#64748b;">Klik tombol di kiri untuk memulai pengujian</td></tr>';
        document.getElementById('dateRangeInfo').textContent = '';
        runtimeChart.data.labels = [];
        runtimeChart.data.datasets[0].data = [];
        runtimeChart.data.datasets[1].data = [];
        runtimeChart.data.datasets[0].hidden = false;
        runtimeChart.data.datasets[1].hidden = false;
        runtimeChart.update();
    }

    muatDaftarDataset();
</script>
</body>
</html>