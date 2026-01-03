const mazeCanvas = document.getElementById("mazeCanvas");

const agentBtn = document.getElementById("agentBtn");
const solveBtn = document.getElementById("solveBtn");

document.getElementById("generateBtn").onclick = async () => {
  const rows = Number(document.getElementById("rowsInput").value);
  const cols = Number(document.getElementById("colsInput").value);

  await fetch(`/maze/generate?rows=${rows}&cols=${cols}`, {
    method: "POST"
  });

  loadMaze();
};

document.getElementById("solveBtn").onclick = async () => {
    const sr = Number(document.getElementById("srInput").value);
    const sc = Number(document.getElementById("scInput").value);
    const er = Number(document.getElementById("erInput").value);
    const ec = Number(document.getElementById("ecInput").value);

    const formData = new URLSearchParams();
    formData.append("sr", sr);
    formData.append("sc", sc);
    formData.append("er", er);
    formData.append("ec", ec);

    const res = await fetch("/maze/solve", {
        method: "POST",
        headers: { "Content-Type": "application/x-www-form-urlencoded" },
        body: formData.toString()
    });

    const path = await res.json();
    drawPath(path);
};
document.getElementById("exportBtn").onclick = async () => {
    const res = await fetch("/maze/export");
    const blob = await res.blob();
    const url = URL.createObjectURL(blob);

    const a = document.createElement("a");
    a.href = url;
    a.download = "maze.txt";
    a.click();

    URL.revokeObjectURL(url);
};
document.getElementById("importBtn").onclick = () => {
    const input = document.createElement("input");
    input.type = "file";
    input.accept = ".txt";

    input.onchange = async (e) => {
        const file = e.target.files[0];
        const content = await file.text(); 

        await fetch("/maze/import", {
            method: "POST",
            headers: { "Content-Type": "text/plain" },
            body: content
        });

        await loadMaze();
    };

    input.click();
};
document.getElementById("resetBtn").onclick = () => {
  const ctx = mazeCanvas.getContext("2d");
  ctx.clearRect(0, 0, 500, 500);
};

function drawMaze(maze) {
  const ctx = mazeCanvas.getContext("2d");
  ctx.clearRect(0, 0, 500, 500);

  const rows = maze.rows;
  const cols = maze.cols;

  const w = 500 / cols;
  const h = 500 / rows;

  ctx.lineWidth = 2;
  ctx.strokeStyle = "black";

  for (let r = 0; r < rows; r++) {
    for (let c = 0; c < cols; c++) {
      const x = c * w;
      const y = r * h;

      if (maze.right[r][c]) {
        ctx.beginPath();
        ctx.moveTo(x + w, y);
        ctx.lineTo(x + w, y + h);
        ctx.stroke();
      }

      if (maze.bottom[r][c]) {
        ctx.beginPath();
        ctx.moveTo(x, y + h);
        ctx.lineTo(x + w, y + h);
        ctx.stroke();
      }
    }
  }
}

let currentMaze = null; 

async function loadMaze() {
    const res = await fetch("/maze");
    currentMaze = await res.json();
    drawMaze(currentMaze);
}

function drawPath(path) {
    if (!currentMaze) return;

    const ctx = mazeCanvas.getContext("2d");
    const cellWidth = 500 / currentMaze.cols;
    const cellHeight = 500 / currentMaze.rows;

    ctx.strokeStyle = "red";
    ctx.lineWidth = 2;

    for (let i = 1; i < path.length; i++) {
        const p1 = path[i - 1];
        const p2 = path[i];

        const x1 = p1.col * cellWidth + cellWidth / 2;
        const y1 = p1.row * cellHeight + cellHeight / 2;
        const x2 = p2.col * cellWidth + cellWidth / 2;
        const y2 = p2.row * cellHeight + cellHeight / 2;

        ctx.beginPath();
        ctx.moveTo(x1, y1);
        ctx.lineTo(x2, y2);
        ctx.stroke();
    }
}