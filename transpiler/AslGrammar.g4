grammar AslGrammar;


prog: (initialGoal | initialBelief)* plan* EOF;

//  sono entrabmi la parte iniziale 
//  di un agente ASL
//  !goal <- l'obbiettivo che verrà avviato 
//  goal  <- credenza del agente
initialGoal: '!' atom '.';  // si riferisce a tutte le credenze che iniziano con !
initialBelief: atom '.';    // si riferisce a tutte le credenze che iniziano con atom

//  piano all'interno dell'agente 
plan: trigger (':' context)? '<-' body '.';

//  piano attivo con ! 
//  query con ?
//  il '+' c'è quasi sempre 
//  il '-' c'è solo nel caso in cui is voglia rimuovere qualcosa
trigger: ('+' | '-') ('!' | '?')? atom;

//  tutte le parti atomiche presenti all'interno 
//  di un agente ASL, quasi tutte hanno quase sempre 
//  annotazioni o parametri
atom: ID (params)? (annots)?;

//  serve per parsare le varie annotazioni che 
//  possono essere presenti nelle annotazioni
annots: '[' term (',' term)* ']';

//  serve per parsare i vari parametri che 
//  possono essere presenti 
params: '(' term (',' term)* ')';

//  parte per dare un contesto ai vari piani 
//  presenti all'interno dell'agente
context: 'true' 
       | literal ('&' literal)*;

literal: ('not')? atom;

//  o un solo element o tanti element
//  tutti quanti separati da ; 
body: element (';' element)*;
element: action | goal | update;
action: '.' ID (params)?;
goal: ('!' | '?') atom;
update: ('+' | '-') atom;

term: VAR | ID | NUMBER | STRING | atom;

ID: [a-z][a-zA-Z0-9_]*;
VAR: [A-Z][a-zA-Z0-9_]*;
NUMBER: [0-9]+('.'[0-9]+)?;
STRING: '"' .*? '"';

WS: [ \t\r\n]+ -> skip;