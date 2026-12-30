#ifndef eth_error_codeH
#define eth_error_codeH

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   C O M P I L A D O R
// =============================================================================

// _____________________________________________________________________________
// ------ L I B R E R I A S   P R O P I A S   D E L   P R O Y E C T O
// =============================================================================

// _____________________________________________________________________________
// ------ D E F I N I C I O N   D E   C O N S T A N T E S
// =============================================================================

#define eth_error_code_start        -10000

#define EETH_NONE                   0

#define EETH_CONNECT            (eth_error_code_start - 1)
#define charEETH_CONNECT        "Error de conexión TCP"

#define EETH_CONNECT_TIMEOUT           (eth_error_code_start - 2)
#define charEETH_CONNECT_TIMEOUT        "Timeout en la conexión TCP"

#define EETH_IP_ADDRESS            (eth_error_code_start - 3)
#define charEETH_IP_ADDRESS       "Error IP Address"

#define EETH_SOCKET            (eth_error_code_start - 4)
#define charEETH_SOCKET       "Error, socked invalid"

#define EETH_PALLET_R_FLUSH			(eth_error_code_start - 5)
#define charEETH_PALLET_R_FLUSH       "Error recepción UDP: (p_header->flags.bit.flush)"

#define EETH_PALLET_R_PALLET_TIMEOUT	(eth_error_code_start - 6)
#define charEETH_PALLET_R_PALLET_TIMEOUT      "Error recepción UDP: (Tiempo de espera entre cajas sobrepasado)"

#define EETH_PALLET_R_NO_MEM_IN_BUFFER	(eth_error_code_start - 7)
#define charEETH_PALLET_R_NO_MEM_IN_BUFFER       "Error recepción UDP: (Tamaño insuficiente de buffer)"

#define EETH_RANGO            (eth_error_code_start - 8)
#define charEETH_RANGO        "Error, parámetro fuera de rango"

// _____________________________________________________________________________
// ------ T I P O S   D E   D A T O S
// =============================================================================

// _____________________________________________________________________________
// ------ V A R I A B L E S   G L O B A L E S
// =============================================================================

// _____________________________________________________________________________
// ------ P R O T O T I P O   D E   F U N C I O N E S
// =============================================================================

int ETH_GetErrorCode (int error_code, char *str);

#endif


