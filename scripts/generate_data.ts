import fs from 'fs';
import path from 'path';
import languages from '../third_party/bigfive-web/packages/questions/src/data/languages';

const dataOutputDir = path.join(__dirname, '..', 'data');
if (!fs.existsSync(dataOutputDir)) {
  fs.mkdirSync(dataOutputDir, { recursive: true });
}

// Write languages list
fs.writeFileSync(
  path.join(dataOutputDir, 'languages.json'),
  JSON.stringify(languages, null, 2)
);

const allQuestions: any = {};
const allChoices: any = {};
const allResults: any = {};

for (const lang of languages) {
    const code = lang.code;
    
    try {
        const questions = require(`../third_party/bigfive-web/packages/questions/src/data/${code}/questions`).default;
        allQuestions[code] = questions;
    } catch (e) {
        console.warn(`[Warning] Missing questions for ${code}`);
    }

    try {
        const choices = require(`../third_party/bigfive-web/packages/questions/src/data/${code}/choices`).default;
        allChoices[code] = choices;
    } catch (e) {
        console.warn(`[Warning] Missing choices for ${code}`);
    }

    try {
        // Some directories might just export default from index.ts
        const results = require(`../third_party/bigfive-web/packages/results/src/data/${code}`).default;
        allResults[code] = results;
    } catch (e) {
        // Check if we have a generated translation file
        const translationPath = path.join(dataOutputDir, 'translations', 'results', `${code}.json`);
        if (fs.existsSync(translationPath)) {
            console.log(`[Info] Using Gemini translation for results in ${code}`);
            allResults[code] = JSON.parse(fs.readFileSync(translationPath, 'utf8'));
        } else {
            console.warn(`[Warning] Missing results for ${code}. Fallback to en.`);
            allResults[code] = require(`../third_party/bigfive-web/packages/results/src/data/en`).default;
        }
    }
}

fs.writeFileSync(path.join(dataOutputDir, 'questions.json'), JSON.stringify(allQuestions));
fs.writeFileSync(path.join(dataOutputDir, 'choices.json'), JSON.stringify(allChoices));
fs.writeFileSync(path.join(dataOutputDir, 'results.json'), JSON.stringify(allResults));

console.log('Multi-language data successfully extracted and generated as JSON in "data" directory.');
