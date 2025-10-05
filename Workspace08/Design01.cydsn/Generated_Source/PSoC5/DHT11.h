/*******************************************************************************
* File Name: DHT11.h  
* Version 2.20
*
* Description:
*  This file contains Pin function prototypes and register defines
*
* Note:
*
********************************************************************************
* Copyright 2008-2015, Cypress Semiconductor Corporation.  All rights reserved.
* You may use this file only in accordance with the license, terms, conditions, 
* disclaimers, and limitations in the end user license agreement accompanying 
* the software package with which this file was provided.
*******************************************************************************/

#if !defined(CY_PINS_DHT11_H) /* Pins DHT11_H */
#define CY_PINS_DHT11_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "DHT11_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 DHT11__PORT == 15 && ((DHT11__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    DHT11_Write(uint8 value);
void    DHT11_SetDriveMode(uint8 mode);
uint8   DHT11_ReadDataReg(void);
uint8   DHT11_Read(void);
void    DHT11_SetInterruptMode(uint16 position, uint16 mode);
uint8   DHT11_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the DHT11_SetDriveMode() function.
     *  @{
     */
        #define DHT11_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define DHT11_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define DHT11_DM_RES_UP          PIN_DM_RES_UP
        #define DHT11_DM_RES_DWN         PIN_DM_RES_DWN
        #define DHT11_DM_OD_LO           PIN_DM_OD_LO
        #define DHT11_DM_OD_HI           PIN_DM_OD_HI
        #define DHT11_DM_STRONG          PIN_DM_STRONG
        #define DHT11_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define DHT11_MASK               DHT11__MASK
#define DHT11_SHIFT              DHT11__SHIFT
#define DHT11_WIDTH              1u

/* Interrupt constants */
#if defined(DHT11__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in DHT11_SetInterruptMode() function.
     *  @{
     */
        #define DHT11_INTR_NONE      (uint16)(0x0000u)
        #define DHT11_INTR_RISING    (uint16)(0x0001u)
        #define DHT11_INTR_FALLING   (uint16)(0x0002u)
        #define DHT11_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define DHT11_INTR_MASK      (0x01u) 
#endif /* (DHT11__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define DHT11_PS                     (* (reg8 *) DHT11__PS)
/* Data Register */
#define DHT11_DR                     (* (reg8 *) DHT11__DR)
/* Port Number */
#define DHT11_PRT_NUM                (* (reg8 *) DHT11__PRT) 
/* Connect to Analog Globals */                                                  
#define DHT11_AG                     (* (reg8 *) DHT11__AG)                       
/* Analog MUX bux enable */
#define DHT11_AMUX                   (* (reg8 *) DHT11__AMUX) 
/* Bidirectional Enable */                                                        
#define DHT11_BIE                    (* (reg8 *) DHT11__BIE)
/* Bit-mask for Aliased Register Access */
#define DHT11_BIT_MASK               (* (reg8 *) DHT11__BIT_MASK)
/* Bypass Enable */
#define DHT11_BYP                    (* (reg8 *) DHT11__BYP)
/* Port wide control signals */                                                   
#define DHT11_CTL                    (* (reg8 *) DHT11__CTL)
/* Drive Modes */
#define DHT11_DM0                    (* (reg8 *) DHT11__DM0) 
#define DHT11_DM1                    (* (reg8 *) DHT11__DM1)
#define DHT11_DM2                    (* (reg8 *) DHT11__DM2) 
/* Input Buffer Disable Override */
#define DHT11_INP_DIS                (* (reg8 *) DHT11__INP_DIS)
/* LCD Common or Segment Drive */
#define DHT11_LCD_COM_SEG            (* (reg8 *) DHT11__LCD_COM_SEG)
/* Enable Segment LCD */
#define DHT11_LCD_EN                 (* (reg8 *) DHT11__LCD_EN)
/* Slew Rate Control */
#define DHT11_SLW                    (* (reg8 *) DHT11__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define DHT11_PRTDSI__CAPS_SEL       (* (reg8 *) DHT11__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define DHT11_PRTDSI__DBL_SYNC_IN    (* (reg8 *) DHT11__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define DHT11_PRTDSI__OE_SEL0        (* (reg8 *) DHT11__PRTDSI__OE_SEL0) 
#define DHT11_PRTDSI__OE_SEL1        (* (reg8 *) DHT11__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define DHT11_PRTDSI__OUT_SEL0       (* (reg8 *) DHT11__PRTDSI__OUT_SEL0) 
#define DHT11_PRTDSI__OUT_SEL1       (* (reg8 *) DHT11__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define DHT11_PRTDSI__SYNC_OUT       (* (reg8 *) DHT11__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(DHT11__SIO_CFG)
    #define DHT11_SIO_HYST_EN        (* (reg8 *) DHT11__SIO_HYST_EN)
    #define DHT11_SIO_REG_HIFREQ     (* (reg8 *) DHT11__SIO_REG_HIFREQ)
    #define DHT11_SIO_CFG            (* (reg8 *) DHT11__SIO_CFG)
    #define DHT11_SIO_DIFF           (* (reg8 *) DHT11__SIO_DIFF)
#endif /* (DHT11__SIO_CFG) */

/* Interrupt Registers */
#if defined(DHT11__INTSTAT)
    #define DHT11_INTSTAT            (* (reg8 *) DHT11__INTSTAT)
    #define DHT11_SNAP               (* (reg8 *) DHT11__SNAP)
    
	#define DHT11_0_INTTYPE_REG 		(* (reg8 *) DHT11__0__INTTYPE)
#endif /* (DHT11__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_DHT11_H */


/* [] END OF FILE */
