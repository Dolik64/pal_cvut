// Volitelny vyvojovy test: Node + Playwright + mistni Chrome (pro cteni prirucky nejsou potreba).
const { chromium } = require(process.env.PAL_PLAYWRIGHT || 'playwright');
const {pathToFileURL} = require('url');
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
  for(const opt of ['path','network','word','text','shape','number','structure']) {
   await page.locator('#problem').selectOption(opt);
   const missing=await page.locator('#choice a').evaluateAll(as=>as.filter(a=>!document.getElementById(a.hash.slice(1))).map(a=>a.hash));
   assert(missing.length===0,'chooser links '+missing);
  }
  await page.locator('a.btn.primary').click();await page.waitForSelector('#file-DIAGNOSTIKA-md.active');
  assert(await page.locator('#index').isHidden(),'hide index');assert(await page.locator('.article.active').count()===1,'single article');
  if(shots)await page.screenshot({path:path.join(shots,'article.png')});
  await page.goto(file+'#file-algoritmy-aho-md');
  assert(await page.locator('#file-algoritmy-aho-md').isVisible(),'deep link');
  await page.locator('#file-algoritmy-aho-md a[href="#file-sablony-retezce-hpp"]').click();
  await page.waitForSelector('#file-sablony-retezce-hpp.active');
  await page.locator('#file-sablony-retezce-hpp button.copy').click();
  await page.waitForFunction(()=>/Zkopírováno|Text označen/.test(document.querySelector('#file-sablony-retezce-hpp button.copy').textContent));
  await page.goto(file+'#file-TRENINK-md');await page.locator('#file-TRENINK-md summary').first().click();
  assert(await page.locator('#file-TRENINK-md details').first().getAttribute('open')!==null,'practice');
  await page.setViewportSize({width:390,height:844});await page.goto(file);
  if(shots)await page.screenshot({path:path.join(shots,'mobile.png')});
  assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'mobile overflow');
  await page.locator('a.btn.primary').click();assert(await page.evaluate(()=>document.documentElement.scrollWidth<=innerWidth),'article overflow');
  await page.emulateMedia({colorScheme:'dark'});if(shots)await page.screenshot({path:path.join(shots,'dark.png')});
  const nojs=await browser.newContext({javaScriptEnabled:false,offline:true});const p=await nojs.newPage();await p.goto(file);
  assert(await p.locator('#file-DIAGNOSTIKA-md').isVisible(),'noJS readable');
  assert(errors.length===0,'JS errors '+errors.join());
  console.log('OK: offline file, 34 cards, search, filters, 7 chooser branches, deep links, code copy, practice, mobile, no JS; no page errors');
 } finally {await browser.close()}
})().catch(e=>{console.error(e.message);process.exit(1)});
