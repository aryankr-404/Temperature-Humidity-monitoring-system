/*******************************************************************************
* File Name: DHT22.h  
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

#if !defined(CY_PINS_DHT22_H) /* Pins DHT22_H */
#define CY_PINS_DHT22_H

#include "cytypes.h"
#include "cyfitter.h"
#include "cypins.h"
#include "DHT22_aliases.h"

/* APIs are not generated for P15[7:6] */
#if !(CY_PSOC5A &&\
	 DHT22__PORT == 15 && ((DHT22__MASK & 0xC0) != 0))


/***************************************
*        Function Prototypes             
***************************************/    

/**
* \addtogroup group_general
* @{
*/
void    DHT22_Write(uint8 value);
void    DHT22_SetDriveMode(uint8 mode);
uint8   DHT22_ReadDataReg(void);
uint8   DHT22_Read(void);
void    DHT22_SetInterruptMode(uint16 position, uint16 mode);
uint8   DHT22_ClearInterrupt(void);
/** @} general */

/***************************************
*           API Constants        
***************************************/
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup driveMode Drive mode constants
     * \brief Constants to be passed as "mode" parameter in the DHT22_SetDriveMode() function.
     *  @{
     */
        #define DHT22_DM_ALG_HIZ         PIN_DM_ALG_HIZ
        #define DHT22_DM_DIG_HIZ         PIN_DM_DIG_HIZ
        #define DHT22_DM_RES_UP          PIN_DM_RES_UP
        #define DHT22_DM_RES_DWN         PIN_DM_RES_DWN
        #define DHT22_DM_OD_LO           PIN_DM_OD_LO
        #define DHT22_DM_OD_HI           PIN_DM_OD_HI
        #define DHT22_DM_STRONG          PIN_DM_STRONG
        #define DHT22_DM_RES_UPDWN       PIN_DM_RES_UPDWN
    /** @} driveMode */
/** @} group_constants */
    
/* Digital Port Constants */
#define DHT22_MASK               DHT22__MASK
#define DHT22_SHIFT              DHT22__SHIFT
#define DHT22_WIDTH              1u

/* Interrupt constants */
#if defined(DHT22__INTSTAT)
/**
* \addtogroup group_constants
* @{
*/
    /** \addtogroup intrMode Interrupt constants
     * \brief Constants to be passed as "mode" parameter in DHT22_SetInterruptMode() function.
     *  @{
     */
        #define DHT22_INTR_NONE      (uint16)(0x0000u)
        #define DHT22_INTR_RISING    (uint16)(0x0001u)
        #define DHT22_INTR_FALLING   (uint16)(0x0002u)
        #define DHT22_INTR_BOTH      (uint16)(0x0003u) 
    /** @} intrMode */
/** @} group_constants */

    #define DHT22_INTR_MASK      (0x01u) 
#endif /* (DHT22__INTSTAT) */


/***************************************
*             Registers        
***************************************/

/* Main Port Registers */
/* Pin State */
#define DHT22_PS                     (* (reg8 *) DHT22__PS)
/* Data Register */
#define DHT22_DR                     (* (reg8 *) DHT22__DR)
/* Port Number */
#define DHT22_PRT_NUM                (* (reg8 *) DHT22__PRT) 
/* Connect to Analog Globals */                                                  
#define DHT22_AG                     (* (reg8 *) DHT22__AG)                       
/* Analog MUX bux enable */
#define DHT22_AMUX                   (* (reg8 *) DHT22__AMUX) 
/* Bidirectional Enable */                                                        
#define DHT22_BIE                    (* (reg8 *) DHT22__BIE)
/* Bit-mask for Aliased Register Access */
#define DHT22_BIT_MASK               (* (reg8 *) DHT22__BIT_MASK)
/* Bypass Enable */
#define DHT22_BYP                    (* (reg8 *) DHT22__BYP)
/* Port wide control signals */                                                   
#define DHT22_CTL                    (* (reg8 *) DHT22__CTL)
/* Drive Modes */
#define DHT22_DM0                    (* (reg8 *) DHT22__DM0) 
#define DHT22_DM1                    (* (reg8 *) DHT22__DM1)
#define DHT22_DM2                    (* (reg8 *) DHT22__DM2) 
/* Input Buffer Disable Override */
#define DHT22_INP_DIS                (* (reg8 *) DHT22__INP_DIS)
/* LCD Common or Segment Drive */
#define DHT22_LCD_COM_SEG            (* (reg8 *) DHT22__LCD_COM_SEG)
/* Enable Segment LCD */
#define DHT22_LCD_EN                 (* (reg8 *) DHT22__LCD_EN)
/* Slew Rate Control */
#define DHT22_SLW                    (* (reg8 *) DHT22__SLW)

/* DSI Port Registers */
/* Global DSI Select Register */
#define DHT22_PRTDSI__CAPS_SEL       (* (reg8 *) DHT22__PRTDSI__CAPS_SEL) 
/* Double Sync Enable */
#define DHT22_PRTDSI__DBL_SYNC_IN    (* (reg8 *) DHT22__PRTDSI__DBL_SYNC_IN) 
/* Output Enable Select Drive Strength */
#define DHT22_PRTDSI__OE_SEL0        (* (reg8 *) DHT22__PRTDSI__OE_SEL0) 
#define DHT22_PRTDSI__OE_SEL1        (* (reg8 *) DHT22__PRTDSI__OE_SEL1) 
/* Port Pin Output Select Registers */
#define DHT22_PRTDSI__OUT_SEL0       (* (reg8 *) DHT22__PRTDSI__OUT_SEL0) 
#define DHT22_PRTDSI__OUT_SEL1       (* (reg8 *) DHT22__PRTDSI__OUT_SEL1) 
/* Sync Output Enable Registers */
#define DHT22_PRTDSI__SYNC_OUT       (* (reg8 *) DHT22__PRTDSI__SYNC_OUT) 

/* SIO registers */
#if defined(DHT22__SIO_CFG)
    #define DHT22_SIO_HYST_EN        (* (reg8 *) DHT22__SIO_HYST_EN)
    #define DHT22_SIO_REG_HIFREQ     (* (reg8 *) DHT22__SIO_REG_HIFREQ)
    #define DHT22_SIO_CFG            (* (reg8 *) DHT22__SIO_CFG)
    #define DHT22_SIO_DIFF           (* (reg8 *) DHT22__SIO_DIFF)
#endif /* (DHT22__SIO_CFG) */

/* Interrupt Registers */
#if defined(DHT22__INTSTAT)
    #define DHT22_INTSTAT            (* (reg8 *) DHT22__INTSTAT)
    #define DHT22_SNAP               (* (reg8 *) DHT22__SNAP)
    
	#define DHT22_0_INTTYPE_REG 		(* (reg8 *) DHT22__0__INTTYPE)
#endif /* (DHT22__INTSTAT) */

#endif /* CY_PSOC5A... */

#endif /*  CY_PINS_DHT22_H */


/* [] END OF FILE */
