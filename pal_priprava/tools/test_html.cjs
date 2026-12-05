// Volitelny vyvojovy test: Node + Playwright + mistni Chrome (pro cteni prirucky nejsou potreba).
const { chromium } = require(process.env.PAL_PLAYWRIGHT || 'playwright');
const {pathToFileURL,fileURLToPath} = require('url');
const path = require('path');
const fs = require('fs');
(async()=> {
 const browser = await chromium.launch({executablePath:process.env.PAL_CHROME || '/usr/bin/google-chrome',headless:true,args:['--no-sandbox','--disable-dev-shm-usage']});
 try {
  const context = await browser.newContext({viewport:{width:1360,height:1000},offline:true});
  const page = await context.newPage(); page.setDefaultTimeout(10000);
  const errors=[];page.on('pageerror',e=>errors.push(e.message));
  const file=pathToFileURL(path.resolve(process.argv[2] || path.join(__dirname,'../START.html'))).href;
  const shots=process.env.PAL_SCREENSHOTS; if(shots)fs.mkdirSync(shots,{recursive:true});
  const assert=(ok,message)=>{if(!ok)throw new Error(message)};
  await page.goto(file);await page.waitForSelector('#results .card');
  assert(await page.locator('#results .card').count()===34,'34 cards');
  if(shots)await page.screenshot({path:path.join(shots,'desktop.png')});
  await page.locator('#query').fill('epsilon');assert(await page.locator('#results .card').count()>0,'search epsilon');
  await page.locator('#group').selectOption('Automaty');
  assert(await page.locator('#results .card').count()>0,'filtered results');
  assert(await page.locator('#results .card .tag:not(.status)').evaluateAll(xs=>xs.every(x=>x.textContent==='Automaty')),'filter group');
  await page.locator('#query').fill('nenalezitelnyslovnirobot');assert(await page.locator('#results .card').count()===0,'no hits');
  await page.locator('#query').fill('');await page.locator('#group').selectOption('');
  await page.locator('.hero a[href="#obrazky-zadani"]').click();
  assert(await page.locator('.visual-gallery .visual-card').count()===18,'18 original screenshots');
  for(const img of await page.locator('.visual-gallery img').all()){
   await img.scrollIntoViewIfNeeded();await img.evaluate(im=>im.decode());
   assert(await img.evaluate(im=>im.naturalWidth===2880),'gallery preview loaded');
  }
  await page.evaluate(()=>window.scrollTo(0,0));
  if(shots)await page.screenshot({path:path.join(shots,'obrazky-prehled.png')});
  const imageLinks=await page.locator('.visual-gallery .visual-card').evaluateAll(as=>as.map(a=>a.hash));
  for(const hash of imageLinks){
   await page.goto(file+hash);
   const img=page.locator('.article.active .statement-image img').first();
   await img.scrollIntoViewIfNeeded();
   await img.evaluate(im=>im.decode());
   assert(await img.evaluate(im=>im.naturalWidth===2880&&im.naturalHeight===1620),'original image loaded '+hash);
  }
  await page.goto(file+'#file-karty-swimming-pools-md');
  await page.locator('.article.active a[href="#obrazky-swimming-pools"]').click();
  const zoom=page.locator('.article.active .image-zoom');await zoom.click();
  assert(await zoom.getAttribute('aria-pressed')==='true','native image zoom');
  assert(await page.locator('.article.active .image-viewport').evaluate(v=>v.scrollWidth>v.clientWidth),'native image can pan');
  await zoom.click();
  assert(await zoom.getAttribute('aria-pressed')==='false','fit image');
  if(shots)await page.screenshot({path:path.join(shots,'obrazky-zadani.png')});
  await page.goto(file);await page.locator('#group').selectOption('Obrázky zadání');
  assert(await page.locator('#results .card').count()===18,'image search category');
  await page.locator('#query').fill('snow');assert(await page.locator('#results .card').count()===1,'new task searchable');
  await page.locator('#query').fill('');await page.locator('#group').selectOption('');
  for(const opt of ['path','network','word','text','shape','number','structure']) {
   await page.locator('#problem').selectOption(opt);
   const missing=await page.locator('#choice a').evaluateAll(as=>as.filter(a=>!document.getElementById(a.hash.slice(1))).map(a=>a.hash));
   assert(missing.length===0,'chooser links '+missing);
  }
  await page.locator('a.btn.primary').click();await page.waitForSelector('#file-DIAGNOSTIKA-md.active');
  assert(await page.locator('#index').isHidden(),'hide index');assert(await page.locator('.article.active').count()===1,'single article');
  if(shots)await page.screenshot({path:path.join(shots,'article.png')});
  // Cesta od noveho zadani ke konkretnimu kopirovatelnemu programu.
  await page.locator('#file-DIAGNOSTIKA-md a[href="#file-algoritmy-slova-md"]').click();
  const words=page.locator('#file-algoritmy-slova-md');
  assert(await words.locator('pre.syntax-code').count()===2,'DFA and NFA inline programs');
  await words.locator('nav[aria-label="Přímý přístup ke kódu"] a').nth(1).click();
  assert(await words.isVisible(),'jump to word code preserves article');
  assert((await words.locator('pre.syntax-code').nth(1).textContent()).includes('int main()'),'full word program');
  if(shots)await page.screenshot({path:path.join(shots,'prime-slovo-kod.png')});
  const recipes=JSON.parse(fs.readFileSync(path.join(path.dirname(fileURLToPath(file)),'algoritmy.json'),'utf8'));
  for(const recipe of recipes){
   const target='file-algoritmy-'+recipe.id.replaceAll('_','-')+'-md';
   const section=page.locator('#'+target);
   assert(await section.locator('pre.syntax-code').count()>0,'inline code for '+recipe.id);
   const downloads=await section.locator('a[href^="postupy/"]').evaluateAll(as=>as.map(a=>a.getAttribute('href')));
   const texts=await section.locator('pre.syntax-code').allTextContents();
   assert(downloads.length===texts.length,'one download per program '+recipe.id);
   for(let i=0;i<downloads.length;i++)assert(texts[i]===fs.readFileSync(path.join(path.dirname(fileURLToPath(file)),downloads[i]),'utf8').trimEnd()+'\n','inline program matches source '+downloads[i]);
  }
  await page.goto(file+'#file-algoritmy-aho-md');
  await page.locator('#file-algoritmy-aho-md details summary').click();
  assert(await page.locator('#file-algoritmy-aho-md').isVisible(),'deep link');
  await page.locator('#file-algoritmy-aho-md a[href="#file-sablony-retezce-hpp"]').click();
  await page.waitForSelector('#file-sablony-retezce-hpp.active');
  await page.locator('#file-sablony-retezce-hpp button.copy').click();
  await page.waitForFunction(()=>/Zkopírováno|Text označen/.test(document.querySelector('#file-sablony-retezce-hpp button.copy').textContent));
  await page.goto(file+'#file-sablony-grafy-hpp');
  const graphCode=page.locator('#file-sablony-grafy-hpp pre.syntax-code');
  const colors=await graphCode.locator('span').evaluateAll(xs=>[...new Set(xs.map(x=>getComputedStyle(x).color))]);
  assert(colors.length>=5,'syntax has distinct token colors');
  const graphText=await graphCode.textContent();
  assert(graphText===fs.readFileSync(path.join(path.dirname(fileURLToPath(file)),'sablony/grafy.hpp'),'utf8'),'highlighted source text unchanged');
  await page.evaluate(()=>Object.defineProperty(navigator,'clipboard',{configurable:true,value:{writeText:async text=>{window.copiedForTest=text}}}));
  await page.locator('#file-sablony-grafy-hpp button.copy').click();
  assert(await page.evaluate(()=>window.copiedForTest)===graphText,'copy returns plain source without markup');
  if(shots)await page.screenshot({path:path.join(shots,'barevny-kod.png')});
  await page.goto(file+'#file-SKRIPTA-ZACNI-md');
  assert(await page.locator('#file-SKRIPTA-ZACNI-md .syntax-code .language-cpp .syn-comment').count()>0,'C++ snippets colored');
  assert(await page.locator('#file-SKRIPTA-ZACNI-md .syntax-code .language-bash span').count()>0,'shell commands colored');
  await page.goto(file+'#file-TRENINK-md');await page.locator('#file-TRENINK-md summary').first().click();
  assert(await page.locator('#file-TRENINK-md details').first().getAttribute('open')!==null,'practice');
  // Novy oddil skript: tri kroky kazde kapitoly a odkazy uvnitr navodu.
  await page.goto(file);await page.locator('.hero a[href="#file-SKRIPTA-md"]').click();
  await page.waitForSelector('#file-SKRIPTA-md.active');
  assert(await page.locator('#file-SKRIPTA-md tbody tr').count()===16,'16 script chapters');
  if(shots)await page.screenshot({path:path.join(shots,'skripta-prehled.png')});
  await page.goto(file+'#file-skripta-navody-12-obousmerna-slova-md');
  const guide=page.locator('#file-skripta-navody-12-obousmerna-slova-md');
  await guide.locator('details summary').click();
  await guide.locator('details a').nth(2).click();
  assert(await guide.isVisible(),'nested heading stays in guide');
  assert(await page.locator('.article.active').count()===1,'nested heading single article');
  await page.goto(file+'#file-skripta-navody-12-obousmerna-slova-md');
  if(shots)await page.screenshot({path:path.join(shots,'skripta-navod.png')});
  await guide.locator('nav a').nth(1).click();
  const code=page.locator('#file-skripta-cpp-12-obousmerna-slova-cpp');
  assert((await code.locator('pre').textContent()).includes('int main('),'standalone main');
  await code.locator('button.copy').click();
  await page.waitForFunction(()=>/Zkopírováno|Text označen/.test(document.querySelector('#file-skripta-cpp-12-obousmerna-slova-cpp button.copy').textContent));
  await code.locator('nav a').nth(2).click();
  assert(await page.locator('#file-skripta-priklady-12-obousmerna-slova-md pre').count()===6,'3 input/output pairs');
  await page.goto(file);await page.locator('#group').selectOption('Skripta – návody');
  assert(await page.locator('#results .card').count()===16,'script search group');
  await page.locator('#query').fill('horizon');
  assert(await page.locator('#results .card').count()===1,'script search without accents');
  await page.locator('#query').fill('');await page.locator('#group').selectOption('');
  await page.setViewportSize({width:390,height:844});await page.goto(file);
  if(shots)await page.screenshot({path:path.join(shots,'mobile.png')});
  assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'mobile overflow');
  await page.goto(file+'#obrazky-swimming-pools');
  await page.locator('.article.active .image-zoom').click();
  assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'zoom stays inside mobile viewport');
  if(shots)await page.screenshot({path:path.join(shots,'obrazky-mobil.png')});
  await page.goto(file);
  await page.locator('a.btn.primary').click();assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'article overflow');
  await page.goto(file+'#file-skripta-navody-12-obousmerna-slova-md');
  assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'script guide overflow');
  if(shots)await page.screenshot({path:path.join(shots,'skripta-mobil.png')});
  await page.emulateMedia({colorScheme:'dark'});if(shots)await page.screenshot({path:path.join(shots,'dark.png')});
  const nojs=await browser.newContext({javaScriptEnabled:false,offline:true});const p=await nojs.newPage();await p.goto(file);
  assert(await p.locator('#file-DIAGNOSTIKA-md').isVisible(),'noJS readable');
  assert(await p.locator('#file-skripta-navody-12-obousmerna-slova-md').isVisible(),'script noJS readable');
  assert(await p.locator('#file-sablony-grafy-hpp .syntax-code .syn-comment').count()>0,'syntax works without JS');
  assert(await p.locator('#obrazky-swimming-pools .statement-image img').isVisible(),'images available without JS');
  assert(await p.locator('#obrazky-swimming-pools .image-zoom').isHidden(),'no inert zoom button without JS');
  assert(errors.length===0,'JS errors '+errors.join());
  console.log('OK: offline file, 34 cards, 16 script chapters, search, filters, 7 chooser branches, deep links, nested headings, code copy, samples, practice, mobile, no JS; no page errors');
 } finally {await browser.close()}
})().catch(e=>{console.error(e.message);process.exit(1)});
