#include "types.h"
#include <stdio.h>

/**
 * Funkce provede výpočet `dividend / divisor`.
 * Výsledek vrací prostřednictvím ukazatele `quotient`.
 *
 * Funkce nic netiskne!
 *
 * @param dividend  Dělenec
 * @param divisor   Dělitel
 * @param quotient  Ukazatel na podíl/kvocient (výsledek)
 *
 * @returns hodnotu true při úspěšném dělení, false jinak
 */
bool divide(int dividend, int divisor, double *quotient) {
  // TODO: Implementujte správné desetinné dělení
  // TODO: Výsledek vraťte prostřednictvím parametru quotient

  if (divisor == 0){
    return false;
  }

  double result = (double) dividend / divisor;
  *quotient = result;

  return true;
}

#ifndef TEST_BUILD

int main(int argc, char *argv[]) {
  int dividend, divisor;
  double quotient;

  // načtení dělence a dělitele ze stdin
  scanf("%d", &dividend);
  scanf("%d", &divisor);

  // TODO: Zavolejte funkci divide s odpovídajícími parametry
  divide (dividend, divisor, &quotient);

  // TODO: Ošetřete případné chybné zpracování,
  //   v případě chyby, vypiště "divide: error" na stdout


  // výpis výsledku dělení
  printf("%.3f\n", quotient);

  return 0;
}

#endif
