#include "web_page.h"

const char PAGE[] = R"HTML(

<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Battery Tester | DAQ System</title>

<style>
:root {
    --bg: #0b1220;
    --panel: #151f30;
    --panel-light: #1c293d;
    --border: #293950;
    --text: #e7eef8;
    --muted: #91a2b8;
    --primary: #14b8a6;
    --primary-hover: #0d9488;
    --blue: #3b82f6;
    --red: #ef4444;
    --input: #0e1929;
}

* {
    box-sizing: border-box;
}

body {
    margin: 0;
    padding: 30px 16px;
    background: var(--bg);
    color: var(--text);
    font-family: Inter, system-ui, -apple-system, sans-serif;
    font-size: 14px;
    line-height: 1.5;
}

.container {
    max-width: 850px;
    margin: auto;
}

/* Header */

.header {
    display: flex;
    align-items: center;
    gap: 15px;
    margin-bottom: 25px;
}

.logo {
    width: 52px;
    height: 52px;
    border-radius: 14px;
    background: #123e46;
    color: #5eead4;
    display: grid;
    place-items: center;
    font-size: 27px;
}

.header h1 {
    font-size: 24px;
    margin: 0;
    font-weight: 700;
    letter-spacing: -0.5px;
}

.header p {
    color: var(--muted);
    margin: 3px 0 0;
    font-size: 13px;
}

/* Status */

.status-card {
    background: linear-gradient(135deg, #172b40, #142333);
    border: 1px solid #28465a;
    border-radius: 14px;
    padding: 18px;
    margin-bottom: 22px;
}

.status-heading {
    display: flex;
    align-items: center;
    gap: 9px;
    margin-bottom: 12px;
    font-weight: 650;
    color: #5eead4;
}

.status-dot {
    width: 9px;
    height: 9px;
    border-radius: 50%;
    background: #14b8a6;
    box-shadow: 0 0 10px #14b8a6;
}

pre {
    margin: 0;
    padding: 13px;
    background: #0c1726;
    border: 1px solid #263b50;
    border-radius: 9px;
    color: #b9d7e8;
    font-family: Consolas, monospace;
    font-size: 12px;
    line-height: 1.7;
    white-space: pre-wrap;
    overflow-wrap: anywhere;
}

/* Cards */

.card {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 14px;
    padding: 22px;
    margin-bottom: 18px;
}

.card-heading {
    display: flex;
    align-items: center;
    gap: 11px;
    margin-bottom: 20px;
    padding-bottom: 14px;
    border-bottom: 1px solid var(--border);
}

.card-icon {
    width: 37px;
    height: 37px;
    border-radius: 10px;
    background: #183b48;
    display: grid;
    place-items: center;
    font-size: 18px;
}

.card-heading h2 {
    font-size: 16px;
    margin: 0;
    font-weight: 650;
}

.card-heading p {
    color: var(--muted);
    font-size: 12px;
    margin: 2px 0 0;
}

/* Form layout */

.grid {
    display: grid;
    grid-template-columns: repeat(2, minmax(0, 1fr));
    gap: 17px 20px;
}

.field {
    min-width: 0;
}

.field label {
    display: block;
    margin-bottom: 7px;
    color: #c5d2e2;
    font-size: 13px;
    font-weight: 550;
}

input:not([type="checkbox"]),
select {
    width: 100%;
    height: 42px;
    padding: 9px 12px;
    border: 1px solid #35465e;
    border-radius: 8px;
    background: var(--input);
    color: var(--text);
    font: inherit;
    outline: none;
    transition: border-color 0.2s, box-shadow 0.2s;
}

input:focus,
select:focus {
    border-color: var(--primary);
    box-shadow: 0 0 0 3px #14b8a620;
}

input[type="checkbox"] {
    width: 17px;
    height: 17px;
    accent-color: var(--primary);
    cursor: pointer;
    vertical-align: middle;
}

.hint {
    color: var(--muted);
    font-size: 11px;
    margin-top: 5px;
}

/* Checkbox */

.checkbox-field {
    display: flex;
    align-items: center;
    gap: 10px;
    padding: 12px;
    background: #102d31;
    border: 1px solid #24534e;
    border-radius: 9px;
    margin-bottom: 17px;
    color: #b9f5e9;
}

/* Safety note */

.notice {
    background: #33291a;
    border: 1px solid #73552b;
    border-radius: 9px;
    padding: 13px 15px;
    color: #f5d9a4;
    font-size: 12px;
    line-height: 1.7;
    margin-top: 19px;
}

.notice strong {
    color: #fbbf24;
}

/* Verification */

.verify {
    display: flex;
    align-items: flex-start;
    gap: 10px;
    padding: 15px;
    margin: 20px 0;
    border: 1px solid #35465e;
    border-radius: 9px;
    background: var(--panel-light);
    color: #d5dfeb;
    font-size: 12px;
}

/* Buttons */

.charge-btn {
    background: #1d4ed8;
    color: #dbeafe;
    border: 1px solid #3b82f6;
}
.charge-btn:hover { background: #1e40af; }

.discharge-btn {
    background: #92400e;
    color: #ffedd5;
    border: 1px solid #d97706;
}
.discharge-btn:hover { background: #78350f; }


.actions {
    display: flex;
    flex-wrap: wrap;
    gap: 10px;
    margin-top: 15px;
}

button {
    border: none;
    border-radius: 8px;
    padding: 12px 20px;
    font: inherit;
    font-weight: 650;
    cursor: pointer;
    transition: 0.2s;
}

button:disabled {
    opacity: 0.4;
    cursor: not-allowed;
    filter: grayscale(40%);
}

.start-btn {
    flex: 1;
    min-width: 160px;
    background: var(--primary);
    color: #062d2a;
}

.start-btn:hover {
    background: #2dd4bf;
}

.stop-btn {
    background: #44232a;
    color: #fca5a5;
    border: 1px solid #783640;
}

.stop-btn:hover {
    background: #672c36;
}

.sync-btn {
    background: #1d3452;
    color: #93c5fd;
    border: 1px solid #31547c;
}

.sync-btn:hover {
    background: #27466b;
}

#msg {
    font-size: 13px;
    color: #5eead4;
    margin-top: 12px;
    overflow-wrap: anywhere;
}

/* Files */

.files-card {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 14px;
    padding: 20px;
}

.files-card h2 {
    font-size: 16px;
    margin: 0 0 7px;
}

.files-card p {
    color: var(--muted);
    font-size: 12px;
}

.files-link {
    display: inline-block;
    margin-top: 8px;
    padding: 10px 15px;
    background: #1b354b;
    border: 1px solid #31566b;
    color: #67e8f9;
    border-radius: 8px;
    text-decoration: none;
    font-weight: 600;
}

.files-link:hover {
    background: #254a60;
}

/* Footer */

footer {
    text-align: center;
    color: #64748b;
    font-size: 11px;
    margin-top: 25px;
}

/* Mobile */

@media(max-width: 600px) {
    body {
        padding: 20px 12px;
    }

    .header h1 {
        font-size: 21px;
    }

    .card {
        padding: 16px;
    }

    .grid {
        grid-template-columns: 1fr;
        gap: 14px;
    }

    .actions {
        flex-direction: column;
    }

    .actions button {
        width: 100%;
    }
}
</style>
</head>

<body>

<div class="container">

    <!-- HEADER -->

    <header class="header">
        <div class="logo">⚡</div>
        <div>
            <h1>Battery Tester</h1>
            <p>NiMH Battery Module Testing & Data Acquisition System</p>
        </div>
    </header>

    <!-- LIVE STATUS -->

    <section class="status-card">
        <div class="status-heading">
            <span class="status-dot"></span>
            SYSTEM STATUS
        </div>
        <pre id="state">Loading system status...</pre>
    </section>

    <!-- MAIN FORM -->

    <form id="f">

        <!-- TEST CONFIGURATION -->

        <section class="card">

            <div class="card-heading">
                <div class="card-icon">⚙️</div>
                <div>
                    <h2>Test Configuration</h2>
                    <p>Configure the battery module and test parameters</p>
                </div>
            </div>

            <div class="grid">

                <div class="field">
                    <label>Module Number</label>
                    <input name="module" type="number"
                        min="1" max="%MAX_ID%"
                        value="%MODULE%" required>
                </div>

                <div class="field">
                    <label>Starting Cycle Number</label>
                    <input name="cycle" type="number"
                        min="1" max="%MAX_ID%"
                        value="%CYCLE%" required>
                </div>

                <div class="field">
                    <label>Test Mode</label>
                    <select name="mode">
                        <option %CAP_SELECTED%>Capacity Test</option>
                        <option %CYC_SELECTED%>Cycling Test</option>
                    </select>
                </div>

                <div class="field">
                    <label>Number of Cycles</label>
                    <input name="count" type="number"
                        min="1" max="%MAX_ID%"
                        value="%COUNT%" required>
                </div>

            </div>
        </section>

        <!-- VOLTAGE AND TEMPERATURE -->

        <section class="card">

            <div class="card-heading">
                <div class="card-icon">🔋</div>
                <div>
                    <h2>Battery Safety Limits</h2>
                    <p>Voltage, temperature and current protection settings</p>
                </div>
            </div>

            <div class="grid">

                <div class="field">
                    <label>Charge Cutoff Voltage (V)</label>
                    <input name="maxV" type="number"
                        min="6.01" max="%HARD_V%"
                        step="0.01" value="%maxV%" required>
                </div>

                <div class="field">
                    <label>Discharge Cutoff Voltage (V)</label>
                    <input name="minV" type="number"
                        min="%FLOOR_V%" max="6.0"
                        step="0.01" value="%minV%" required>
                </div>

                <div class="field">
                    <label>Maximum Battery Temperature (°C)</label>
                    <input name="maxT" type="number"
                        min="1" max="%HARD_T%"
                        step="0.1" value="%maxT%" required>
                </div>

                <div class="field">
                    <label>Maximum Absolute Current (A)</label>
                    <input name="maxI" type="number"
                        min="0.01" max="%MAX_I%"
                        step="0.01" value="%maxI%" required>
                </div>

                <div class="field">
                    <label>Maximum Temperature Rise (°C/min)</label>
                    <input name="rate" type="number"
                        min="0.1" max="%MAX_RATE%"
                        step="0.1" value="%RATE%" required>
                </div>

            </div>
        </section>

        <!-- TIME SETTINGS -->

        <section class="card">

            <div class="card-heading">
                <div class="card-icon">⏱️</div>
                <div>
                    <h2>Rest Period Settings</h2>
                    <p>Configure rest periods between charging and discharging</p>
                </div>
            </div>

            <div class="grid">

                <div class="field">
                    <label>Rest After Charging (minutes)</label>
                    <input name="d1" type="number"
                        min="%REST_CH%" max="%MAX_MIN%"
                        value="%D1%" required>
                </div>

                <div class="field">
                    <label>Rest After Discharging (minutes)</label>
                    <input name="d3" type="number"
                        min="%REST_DIS%" max="%MAX_MIN%"
                        value="%D3%" required>
                </div>

            </div>
        </section>

        <!-- NEGATIVE DELTA VOLTAGE -->

        <section class="card">

            <div class="card-heading">
                <div class="card-icon">📉</div>
                <div>
                    <h2>NiMH Peak Detection</h2>
                    <p>Optional negative delta voltage detection settings</p>
                </div>
            </div>

            <label class="checkbox-field">
                <input name="ndv" type="checkbox" %NDV_CHECK%>
                <span>Enable validated NiMH peak detection</span>
            </label>

            <div class="grid">

                <div class="field">
                    <label>Voltage Drop (mV)</label>
                    <input name="drop" type="number"
                        min="%MIN_DROP%"
                        step="1" value="%DROP%" required>
                </div>

                <div class="field">
                    <label>Initial Holdoff (seconds)</label>
                    <input name="hold" type="number"
                        min="%MIN_HOLD%" max="%MAX_SECONDS%"
                        value="%HOLD%" required>
                </div>

                <div class="field">
                    <label>Confirmation Time (seconds)</label>
                    <input name="confirm" type="number"
                        min="%MIN_CONFIRM%" max="%MAX_SECONDS%"
                        value="%CONFIRM%" required>
                </div>

            </div>

            <div class="notice">
                <strong>⚠ Safety Notice</strong><br>
                Use a protected NiMH charger, current-limited load,
                and verified module-specific limits.
                A voltage reading of 8.6 V alone does not prove
                that the battery is fully charged.
            </div>

        </section>

        <!-- VERIFICATION -->

        <label class="verify">
            <input type="checkbox" name="verified" required>
            <span>
                I have verified the battery condition, charger,
                discharge load, voltage limits, temperature limits,
                and current/time protection settings before starting
                the test.
            </span>
        </label>

        <!-- ACTIONS -->

        <div class="actions">
            <button type="submit" class="start-btn" disabled>
                ▶ Start Test
            </button>

            <button type="button" class="charge-btn" disabled
                onclick="runHalf('/charge')">
                ⚡ Charge
            </button>

            <button type="button" class="discharge-btn" disabled
                onclick="runHalf('/discharge')">
                ↓ Discharge
            </button>

            <button type="button" class="stop-btn" disabled
                onclick="stopOperation()">
                ■ Stop Test
            </button>

            <button type="button" class="sync-btn" disabled
                onclick="sync()">
                ↻ Sync Clock
            </button>
        </div>

        <p id="msg"></p>

    </form>

    <!-- CSV FILES -->

    <section class="files-card">
        <h2>💾 Saved CSV Files</h2>
        <p>
            Access recorded battery test data stored on the
            microSD card. Stop the test before browsing or
            downloading files.
        </p>

        <a href="/files" class="files-link">
            View SD Card Files →
        </a>
    </section>

    <footer>
        NiMH Battery Testing &nbsp;|&nbsp; ESP32 Data Acquisition System
    </footer>

</div>

<!-- JAVASCRIPT -->

<script>

async function cmd(url, body) {
    try {
        let r = await fetch(url, {
            method: 'POST',
            body
        });

        document.getElementById('msg').textContent =
            await r.text();

        return r.ok;

    } catch(e) {
        document.getElementById('msg').textContent = e;
        return false;
    }
}

function setRunningUI(isRunning) {
    document.querySelector('.start-btn').disabled = isRunning;
    document.querySelector('.charge-btn').disabled = isRunning;
    document.querySelector('.discharge-btn').disabled = isRunning;
    document.querySelector('.sync-btn').disabled = isRunning;
    document.querySelector('.stop-btn').disabled = !isRunning;
}

function sync() {
    return cmd('/clock',
        new URLSearchParams({
            epoch: Date.now() / 1000
        })
    );
}

async function stopOperation() {
    await cmd('/stop');
    await update();
}

async function runHalf(endpoint) {
    const form = document.getElementById('f');

    if (!form.reportValidity()) return;

    // Lock the start controls immediately to prevent duplicate requests.
    setRunningUI(true);

    if (!await sync()) {
        await update();
        return;
    }

    await cmd(endpoint,
        new URLSearchParams(new FormData(form))
    );

    await update();
}

document.getElementById('f').onsubmit =
async e => {
    e.preventDefault();

    if (!e.target.reportValidity()) return;

    // Lock the start controls immediately to prevent duplicate requests.
    setRunningUI(true);

    if (!await sync()) {
        await update();
        return;
    }

    await cmd('/start',
        new URLSearchParams(new FormData(e.target))
    );

    await update();
};

async function update() {
    try {
        const response = await fetch('/status');
        const data = await response.text();

        document.getElementById('state').textContent = data;

        const match = data.match(/(?:^|\n)Running: (YES|NO)(?:\n|$)/);

        if (match) {
            setRunningUI(match[1] === 'YES');
        }
    } catch(e) {
        document.getElementById('state').textContent =
            'Unable to connect to ESP32. Controls remain locked until status is available.';
        // If the ESP32 state cannot be confirmed, do not allow another start.
        setRunningUI(true);
    }
}

sync();
update();

setInterval(update, %REFRESH%);

</script>

</body>
</html>

)HTML";
