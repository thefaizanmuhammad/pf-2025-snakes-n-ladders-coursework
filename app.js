"use strict";

const REPOSITORY_URL = "https://github.com/FAIZANMUHAMMAD-311/pf-2025-snakes-n-ladders-coursework";

const SNAKES = new Map([
  [95, 77],
  [99, 60],
  [47, 15],
  [89, 70],
  [94, 73],
]);

const LADDERS = new Map([
  [3, 22],
  [8, 29],
  [44, 76],
  [50, 88],
  [62, 98],
  [21, 58],
]);

const PLAYER_STYLES = [
  { token: "A", className: "token-a" },
  { token: "B", className: "token-b" },
  { token: "C", className: "token-c" },
  { token: "D", className: "token-d" },
];

function buildBoardSequence() {
  const sequence = [];

  for (let visualRow = 0; visualRow < 10; visualRow += 1) {
    const rowTop = 100 - visualRow * 10;

    if (visualRow % 2 === 0) {
      for (let value = rowTop; value >= rowTop - 9; value -= 1) {
        sequence.push(value);
      }
    } else {
      for (let value = rowTop - 9; value <= rowTop; value += 1) {
        sequence.push(value);
      }
    }
  }

  return sequence;
}

function resolveJump(position) {
  if (SNAKES.has(position)) {
    return { type: "snake", from: position, to: SNAKES.get(position) };
  }

  if (LADDERS.has(position)) {
    return { type: "ladder", from: position, to: LADDERS.get(position) };
  }

  return null;
}

function calculateTarget(position, dice) {
  const target = position + dice;
  return target > 100 ? position : target;
}

function rollDiceValue() {
  return Math.floor(Math.random() * 6) + 1;
}

const game = {
  players: [],
  currentPlayer: 0,
  active: false,
  rolling: false,
  rollCount: 0,
};

function initializeBrowserGame() {
  const setupForm = document.querySelector("#setup-form");
  const playerCountInput = document.querySelector("#player-count");
  const playerFields = [...document.querySelectorAll("[data-player-field]")];
  const setupError = document.querySelector("#setup-error");
  const rollButton = document.querySelector("#roll-button");
  const resetButton = document.querySelector("#reset-button");
  const clearLogButton = document.querySelector("#clear-log-button");
  const boardElement = document.querySelector("#board");
  const diceFace = document.querySelector("#dice-face");
  const turnText = document.querySelector("#turn-text");
  const statusText = document.querySelector("#status-text");
  const rollCount = document.querySelector("#roll-count");
  const playerList = document.querySelector("#player-list");
  const turnPill = document.querySelector("#turn-pill");
  const moveMessage = document.querySelector("#move-message");
  const gameLog = document.querySelector("#game-log");
  const resultBanner = document.querySelector("#result-banner");
  const resultTitle = document.querySelector("#result-title");
  const resultCopy = document.querySelector("#result-copy");
  const resultRestartButton = document.querySelector("#result-restart-button");
  const repositoryButton = document.querySelector("#repository-button");

  function delay(milliseconds) {
    return new Promise((resolve) => window.setTimeout(resolve, milliseconds));
  }

  function syncPlayerFields() {
    const playerCount = Number(playerCountInput.value);

    playerFields.forEach((field, index) => {
      field.hidden = index >= playerCount;
    });
  }

  function readPlayers() {
    const count = Number(playerCountInput.value);

    if (!Number.isInteger(count) || count < 1 || count > 4) {
      throw new Error("Choose between one and four players.");
    }

    return Array.from({ length: count }, (_, index) => {
      const input = document.querySelector(`#player-name-${index}`);
      const name = input.value.trim();

      if (!name) {
        throw new Error(`Player ${index + 1} needs a name.`);
      }

      return {
        name,
        position: 0,
        token: PLAYER_STYLES[index].token,
        className: PLAYER_STYLES[index].className,
      };
    });
  }

  function configureRepositoryButton() {
    if (!REPOSITORY_URL) return;
    repositoryButton.href = REPOSITORY_URL;
    repositoryButton.hidden = false;
  }

  function setMessage(message) {
    moveMessage.textContent = message;
    statusText.textContent = message;
  }

  function currentPlayer() {
    return game.players[game.currentPlayer];
  }

  function updateTurnDisplay() {
    if (!game.active || game.players.length === 0) {
      turnText.textContent = "Start a game";
      turnPill.textContent = "Start a game";
      return;
    }

    const player = currentPlayer();
    turnText.textContent = `${player.name} (${player.token})`;
    turnPill.textContent = `${player.name}'s turn`;
  }

  function renderPlayerList() {
    playerList.replaceChildren();

    game.players.forEach((player, index) => {
      const row = document.createElement("div");
      row.className = "player-info-row";

      if (game.active && index === game.currentPlayer) {
        row.classList.add("current");
      }

      const token = document.createElement("span");
      token.className = `mini-token ${player.className}`;
      token.textContent = player.token;
      token.setAttribute("aria-hidden", "true");

      const name = document.createElement("strong");
      name.textContent = player.name;

      const position = document.createElement("span");
      position.textContent = `Square ${player.position}`;

      row.append(token, name, position);
      playerList.append(row);
    });
  }

  function createToken(player) {
    const token = document.createElement("span");
    token.className = `player-token ${player.className}`;
    token.textContent = player.token;
    token.title = `${player.name} at square ${player.position}`;
    return token;
  }

  function renderBoard() {
    boardElement.replaceChildren();
    const sequence = buildBoardSequence();

    for (const square of sequence) {
      const cell = document.createElement("div");
      cell.className = "board-cell";
      cell.setAttribute("role", "gridcell");
      cell.setAttribute("aria-label", `Square ${square}`);
      cell.dataset.square = String(square);

      const visualRow = Math.floor((100 - square) / 10);
      const visualColumn = sequence.indexOf(square) % 10;
      if ((visualRow + visualColumn) % 2 === 1) cell.classList.add("alt");

      const number = document.createElement("span");
      number.className = "cell-number";
      number.textContent = String(square);
      cell.append(number);

      if (LADDERS.has(square)) {
        cell.classList.add("ladder-start");
        const badge = document.createElement("span");
        badge.className = "jump-badge";
        badge.textContent = `L↑${LADDERS.get(square)}`;
        cell.append(badge);
      }

      if (SNAKES.has(square)) {
        cell.classList.add("snake-start");
        const badge = document.createElement("span");
        badge.className = "jump-badge";
        badge.textContent = `S↓${SNAKES.get(square)}`;
        cell.append(badge);
      }

      if (square === 100) {
        cell.classList.add("finish-cell");
        const badge = document.createElement("span");
        badge.className = "jump-badge";
        badge.textContent = "FINISH";
        cell.append(badge);
      }

      const tokens = document.createElement("div");
      tokens.className = "cell-tokens";

      game.players
        .filter((player) => player.position === square)
        .forEach((player) => tokens.append(createToken(player)));

      if (
        game.active &&
        currentPlayer() &&
        currentPlayer().position === square
      ) {
        cell.classList.add("active-player-cell");
      }

      cell.append(tokens);
      boardElement.append(cell);
    }
  }

  function updateRollCount() {
    rollCount.textContent = String(game.rollCount);
  }

  function resetLog() {
    gameLog.replaceChildren();
    const item = document.createElement("li");
    item.className = "empty-log";
    item.textContent = "A new game has started.";
    gameLog.append(item);
  }

  function addLog(message) {
    const placeholder = gameLog.querySelector(".empty-log");
    if (placeholder) placeholder.remove();

    const item = document.createElement("li");
    item.textContent = message;
    gameLog.append(item);
    gameLog.scrollTop = gameLog.scrollHeight;
  }

  function hideResult() {
    resultBanner.hidden = true;
  }

  function showWinner(player) {
    game.active = false;
    rollButton.disabled = true;
    resultTitle.textContent = `${player.name} Wins!`;
    resultCopy.textContent = `${player.name} reached square 100 with token ${player.token}.`;
    resultBanner.hidden = false;
    setMessage(`${player.name} wins the match!`);
    updateTurnDisplay();
    renderPlayerList();
    renderBoard();
    window.requestAnimationFrame(() => resultRestartButton.focus());
  }

  async function animatePlayer(player, destination) {
    while (player.position < destination) {
      player.position += 1;
      renderBoard();
      renderPlayerList();
      await delay(85);
    }
  }

  async function performTurn(dice) {
    const player = currentPlayer();
    const target = calculateTarget(player.position, dice);

    if (target === player.position && player.position + dice > 100) {
      const message = `${player.name} needs an exact roll to reach 100.`;
      addLog(`${player.name} rolled ${dice}, but the move would pass square 100.`);
      setMessage(message);
    } else {
      await animatePlayer(player, target);
      addLog(`${player.name} rolled ${dice} and moved to square ${player.position}.`);

      if (player.position === 100) {
        showWinner(player);
        return;
      }

      const jump = resolveJump(player.position);
      if (jump) {
        await delay(280);
        player.position = jump.to;
        renderBoard();
        renderPlayerList();

        if (jump.type === "snake") {
          addLog(`${player.name} landed on snake ${jump.from} and moved down to ${jump.to}.`);
          setMessage(`Snake bite! ${player.name} moved down to square ${jump.to}.`);
        } else {
          addLog(`${player.name} climbed the ladder from ${jump.from} to ${jump.to}.`);
          setMessage(`${player.name} climbed to square ${jump.to}.`);
        }
      } else {
        setMessage(`${player.name} moved to square ${player.position}.`);
      }
    }

    if (!game.active) return;

    game.currentPlayer = (game.currentPlayer + 1) % game.players.length;
    updateTurnDisplay();
    renderPlayerList();
    renderBoard();
    rollButton.disabled = false;
  }

  async function rollTurn() {
    if (!game.active || game.rolling) return;

    game.rolling = true;
    rollButton.disabled = true;
    diceFace.classList.add("rolling");
    setMessage(`${currentPlayer().name} is rolling the dice…`);

    let dice = 1;
    for (let frame = 0; frame < 12; frame += 1) {
      dice = rollDiceValue();
      diceFace.textContent = String(dice);
      await delay(70);
    }

    diceFace.classList.remove("rolling");
    game.rollCount += 1;
    updateRollCount();
    game.rolling = false;
    await performTurn(dice);
  }

  function startGame(players) {
    game.players = players.map((player) => ({ ...player, position: 0 }));
    game.currentPlayer = 0;
    game.active = true;
    game.rolling = false;
    game.rollCount = 0;

    setupError.hidden = true;
    diceFace.textContent = "–";
    rollButton.disabled = false;
    resetButton.disabled = false;
    clearLogButton.disabled = false;

    hideResult();
    resetLog();
    updateRollCount();
    updateTurnDisplay();
    renderPlayerList();
    renderBoard();
    setMessage(`${currentPlayer().name} starts. Roll the dice.`);
  }

  playerCountInput.addEventListener("change", syncPlayerFields);

  setupForm.addEventListener("submit", (event) => {
    event.preventDefault();

    try {
      startGame(readPlayers());
    } catch (error) {
      setupError.textContent = error instanceof Error ? error.message : "Unable to start the game.";
      setupError.hidden = false;
    }
  });

  rollButton.addEventListener("click", rollTurn);

  resetButton.addEventListener("click", () => {
    if (game.players.length === 0) return;
    startGame(game.players);
  });

  resultRestartButton.addEventListener("click", () => {
    resetButton.click();
  });

  clearLogButton.addEventListener("click", () => {
    gameLog.replaceChildren();
    const item = document.createElement("li");
    item.className = "empty-log";
    item.textContent = "Game log cleared.";
    gameLog.append(item);
  });

  syncPlayerFields();
  configureRepositoryButton();
  renderBoard();
}

if (typeof document !== "undefined") {
  window.addEventListener("DOMContentLoaded", initializeBrowserGame);
}

if (typeof module !== "undefined" && module.exports) {
  module.exports = {
    buildBoardSequence,
    resolveJump,
    calculateTarget,
    rollDiceValue,
  };
}
