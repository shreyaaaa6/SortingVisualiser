
// --------------------------------------------------
// ELEMENTS
// --------------------------------------------------

const algorithm = document.getElementById("algorithm");
const arraySize = document.getElementById("arraySize");
const sizeValue = document.getElementById("sizeValue");
const speed = document.getElementById("speed");

const barContainer = document.getElementById("barContainer");

const generateBtn = document.getElementById("generateBtn");
const customBtn = document.getElementById("customBtn");
const startBtn = document.getElementById("startBtn");
const pauseBtn = document.getElementById("pauseBtn");
const resumeBtn = document.getElementById("resumeBtn");
const nextBtn = document.getElementById("nextBtn");
const resetBtn = document.getElementById("resetBtn");

const customArray = document.getElementById("customArray");

const statusText = document.getElementById("status");
const algorithmTitle = document.getElementById("algorithmTitle");

const comparisonsText = document.getElementById("comparisons");
const swapsText = document.getElementById("swaps");
const writesText = document.getElementById("writes");
const currentStepText = document.getElementById("currentStep");

const description = document.getElementById("description");
const best = document.getElementById("best");
const average = document.getElementById("average");
const worst = document.getElementById("worst");
const space = document.getElementById("space");

// --------------------------------------------------
// VARIABLES
// --------------------------------------------------

let originalArray = [];
let steps = [];
let currentStep = 0;
let animationTimer = null;

let isPaused = false;
let isSorting = false;

// --------------------------------------------------
// ALGORITHM INFORMATION
// --------------------------------------------------

const algorithmInfo = {
    bubble: {
        name: "Bubble Sort",
        description: "Repeatedly compares adjacent elements and swaps them if they are in the wrong order.",
        best: "O(n)",
        average: "O(n²)",
        worst: "O(n²)",
        space: "O(1)"
    },

    selection: {
        name: "Selection Sort",
        description: "Finds the minimum element from the unsorted portion and places it in its correct position.",
        best: "O(n²)",
        average: "O(n²)",
        worst: "O(n²)",
        space: "O(1)"
    },

    insertion: {
        name: "Insertion Sort",
        description: "Builds a sorted portion of the array by inserting each new element into its correct position.",
        best: "O(n)",
        average: "O(n²)",
        worst: "O(n²)",
        space: "O(1)"
    },

    merge: {
        name: "Merge Sort",
        description: "Divides the array into smaller parts and merges them back in sorted order using Divide and Conquer.",
        best: "O(n log n)",
        average: "O(n log n)",
        worst: "O(n log n)",
        space: "O(n)"
    },

    quick: {
        name: "Quick Sort",
        description: "Selects a pivot and partitions the array into smaller and larger elements, then sorts both parts recursively.",
        best: "O(n log n)",
        average: "O(n log n)",
        worst: "O(n²)",
        space: "O(log n) average"
    }
};

// --------------------------------------------------
// UPDATE ALGORITHM INFORMATION
// --------------------------------------------------

function updateAlgorithmInfo() {
    const info = algorithmInfo[algorithm.value];

    algorithmTitle.textContent = info.name;
    description.textContent = info.description;

    best.textContent = info.best;
    average.textContent = info.average;
    worst.textContent = info.worst;
    space.textContent = info.space;
}

algorithm.addEventListener("change", updateAlgorithmInfo);

updateAlgorithmInfo();

// --------------------------------------------------
// GENERATE RANDOM ARRAY
// --------------------------------------------------

function generateArray() {
    stopAnimation();

    const size = Number(arraySize.value);

    originalArray = [];

    for (let i = 0; i < size; i++) {
        originalArray.push(
            Math.floor(Math.random() * 90) + 10
        );
    }

    resetSorting();
}

generateBtn.addEventListener("click", generateArray);

// Update array size label
arraySize.addEventListener("input", function () {
    sizeValue.textContent = arraySize.value;
});

// --------------------------------------------------
// DISPLAY ARRAY AS BARS
// --------------------------------------------------

function displayArray(arr, type = "start", index1 = -1, index2 = -1) {

    barContainer.innerHTML = "";

    if (arr.length === 0) return;

    const minValue = Math.min(...arr);
    const maxValue = Math.max(...arr);
    const range = maxValue - minValue || 1;

    arr.forEach((value, index) => {

        const bar = document.createElement("div");
        bar.className = "bar";

        // Bar height
        const height = 20 + ((value - minValue) / range) * 80;

        bar.style.height = height + "%";

        // Bar colors
        if (type === "done") {
            bar.style.background = "#58b98a";
        }
        else if (index === index1 || index === index2) {

            if (type === "compare") {
                bar.style.background = "#f2c14e";
            }
            else if (type === "swap" || type === "write") {
                bar.style.background = "#ed7777";
            }
        }

        // Display values for smaller arrays
        if (arr.length <= 35) {
            bar.textContent = value;
        }

        barContainer.appendChild(bar);
    });
}

// --------------------------------------------------
// RESET SORTING
// --------------------------------------------------

function resetSorting() {
    algorithm.addEventListener("change", resetSorting);
    stopAnimation();

    steps = [];
    currentStep = 0;

    isPaused = false;
    isSorting = false;

    displayArray(originalArray);

    comparisonsText.textContent = 0;
    swapsText.textContent = 0;
    writesText.textContent = 0;
    currentStepText.textContent = 0;

    statusText.textContent = "Ready";
}

resetBtn.addEventListener("click", resetSorting);

// --------------------------------------------------
// CUSTOM ARRAY
// --------------------------------------------------

customBtn.addEventListener("click", function () {

    const input = customArray.value.trim();

    if (!input) {
        alert("Please enter some numbers.");
        return;
    }

    const parts = input.split(",");

    const numbers = parts.map(value => value.trim());

    const valid = numbers.every(value =>
        /^-?\d+$/.test(value) &&
        Number.isSafeInteger(Number(value)) &&
        Math.abs(Number(value)) <= 100000
    );

    if (!valid || numbers.length > 100) {
        alert("Enter 1 to 100 valid integers between -100000 and 100000, separated by commas.");
        return;
    }

    originalArray = numbers.map(Number);

    arraySize.value = originalArray.length;
    sizeValue.textContent = originalArray.length;

    resetSorting();
});

// --------------------------------------------------
// GET SORTING STEPS FROM C++ BACKEND
// --------------------------------------------------

async function getSortingSteps() {

    const algorithmName = algorithm.value;

    // Backend request format:
    // bubble
    // 50,20,40,10

    const requestBody =
        algorithmName + "\n" + originalArray.join(",");

    statusText.textContent = "Generating steps...";

    try {

        const response = await fetch("/sort", {
            method: "POST",
            headers: {
                "Content-Type": "text/plain"
            },
            body: requestBody
        });

        if (!response.ok) {
            const message = await response.text();
            throw new Error(message);
        }

        const data = await response.json();

        steps = data.steps;

        return true;

    } catch (error) {

        alert("Could not sort the array: " + error.message);

        statusText.textContent = "Error";

        return false;
    }
}

// --------------------------------------------------
// DISPLAY ONE SORTING STEP
// --------------------------------------------------

function renderStep() {

    if (currentStep >= steps.length) return;

    const step = steps[currentStep];

    displayArray(
        step.array,
        step.type,
        step.i,
        step.j
    );

    // Calculate statistics up to current step
    let comparisons = 0;
    let swaps = 0;
    let writes = 0;

    for (let i = 0; i <= currentStep; i++) {

        if (steps[i].type === "compare") comparisons++;
        if (steps[i].type === "swap") swaps++;
        if (steps[i].type === "write") writes++;
    }

    comparisonsText.textContent = comparisons;
    swapsText.textContent = swaps;
    writesText.textContent = writes;

    currentStepText.textContent =
        currentStep + 1 + " / " + steps.length;

    if (step.type === "done") {
        statusText.textContent = "Completed!";
    }
    else {
        statusText.textContent = step.type.toUpperCase();
    }
}

// --------------------------------------------------
// MOVE TO NEXT STEP
// --------------------------------------------------

function advanceStep() {

    if (currentStep >= steps.length - 1) {

        stopAnimation();

        isSorting = false;
        isPaused = false;

        statusText.textContent = "Completed!";
        return;
    }

    currentStep++;

    renderStep();

    if (currentStep === steps.length - 1) {

        stopAnimation();

        isSorting = false;
        isPaused = false;

        statusText.textContent = "Completed!";
    }
}

// --------------------------------------------------
// START ANIMATION
// --------------------------------------------------

function playAnimation() {

    stopAnimation();

    if (steps.length === 0) return;

    isSorting = true;
    isPaused = false;

    statusText.textContent = "Sorting...";

    const delay = Number(speed.value);

    animationTimer = setInterval(function () {
        advanceStep();
    }, delay);
}

// --------------------------------------------------
// STOP ANIMATION TIMER
// --------------------------------------------------

function stopAnimation() {

    if (animationTimer !== null) {
        clearInterval(animationTimer);
        animationTimer = null;
    }
}

// --------------------------------------------------
// START BUTTON
// --------------------------------------------------

startBtn.addEventListener("click", async function () {

    if (isSorting || steps.length > 0) return;

    if (originalArray.length === 0) {
        alert("Generate an array first.");
        return;
    }

    const success = await getSortingSteps();

    if (!success) return;

    currentStep = 0;

    renderStep();

    playAnimation();
});

// --------------------------------------------------
// PAUSE BUTTON
// --------------------------------------------------

pauseBtn.addEventListener("click", function () {

    if (!isSorting || isPaused) return;

    stopAnimation();

    isPaused = true;

    statusText.textContent = "Paused";
});

// --------------------------------------------------
// RESUME BUTTON
// --------------------------------------------------

resumeBtn.addEventListener("click", function () {

    if (!isSorting || !isPaused) return;

    playAnimation();
});

// --------------------------------------------------
// NEXT STEP BUTTON
// --------------------------------------------------

nextBtn.addEventListener("click", function () {

    if (steps.length === 0) {
        alert("Click Start Sorting first to generate the steps.");
        return;
    }

    stopAnimation();

    isSorting = false;
    isPaused = false;

    advanceStep();
});

// --------------------------------------------------
// INITIALIZE APPLICATION
// --------------------------------------------------

generateArray();
