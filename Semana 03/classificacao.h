#ifndef CLASSIFICACAO_H
#define CLASSIFICACAO_H

// Classifica o percentual do processo em um dos 4 estados, nesta ordem de prioridade.
inline const char* classificar(float pct) {
  if (pct < 0 || pct > 100) return "FALHA";
  if (pct >= 85) return "PERIGO";
  if (pct >= 70) return "ATENCAO";
  return "NORMAL";
}

#endif
