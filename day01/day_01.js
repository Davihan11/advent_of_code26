const fs = require('fs')

const input = fs.readFileSync('input', 'utf8')
const lines = input.trim().split(/\r?\n/)

let array = []

for (const line of lines ) {
    let number = parseInt(line)
    let found = false;
    for (let j = 0; j < array.length; j++) {
        if (array[j] && array[j].number === number) {
            array[j].count++
            found = true;
            break;
        }
    }
    if (!found) {
        let numberRead = {
            number: number,
            count: 1
        }
        array.push(numberRead)
    }
}

let sorted = array.sort((a, b) => b.count - a.count)
console.log(sorted[0].number * sorted[1].number * sorted[2].number)
sorted = array.sort((a, b) => a.count - b.count)
console.log(sorted[0].number * sorted[1].number * sorted[2].number)
