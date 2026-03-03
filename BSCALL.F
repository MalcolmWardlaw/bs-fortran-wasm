C     =============================================
C     BLACK-SCHOLES EUROPEAN OPTION PRICING MODEL
C     F. BLACK & M. SCHOLES (1973)
C     =============================================
C
      SUBROUTINE BSCALL(S, K, T, R, SIGMA, CPRICE, PPRICE)
      IMPLICIT NONE
      DOUBLE PRECISION S, K, T, R, SIGMA
      DOUBLE PRECISION CPRICE, PPRICE
      DOUBLE PRECISION D1, D2
      DOUBLE PRECISION CND
C
C     COMPUTE D1 AND D2
C
      D1 = (LOG(S/K) + (R + 0.5D0*SIGMA**2)*T)
     &     / (SIGMA*SQRT(T))
      D2 = D1 - SIGMA*SQRT(T)
C
C     EUROPEAN CALL: C = S*N(D1) - K*EXP(-R*T)*N(D2)
C
      CPRICE = S*CND(D1) - K*EXP(-R*T)*CND(D2)
C
C     EUROPEAN PUT VIA PUT-CALL PARITY
C
      PPRICE = CPRICE - S + K*EXP(-R*T)
C
      RETURN
      END
C
C     =============================================
C     FULL BLACK-SCHOLES WITH ALL INTERMEDIATES
C     RETURNS: CPRICE, PPRICE, D1, D2, ND1, ND2, PVK
C     =============================================
C
      SUBROUTINE BSFULL(S, K, T, R, SIGMA,
     &                  CPRICE, PPRICE,
     &                  D1, D2, ND1, ND2, PVK)
      IMPLICIT NONE
      DOUBLE PRECISION S, K, T, R, SIGMA
      DOUBLE PRECISION CPRICE, PPRICE
      DOUBLE PRECISION D1, D2, ND1, ND2, PVK
      DOUBLE PRECISION CND
C
C     COMPUTE D1 AND D2
C
      D1 = (LOG(S/K) + (R + 0.5D0*SIGMA**2)*T)
     &     / (SIGMA*SQRT(T))
      D2 = D1 - SIGMA*SQRT(T)
C
C     CUMULATIVE NORMALS
C
      ND1 = CND(D1)
      ND2 = CND(D2)
C
C     PRESENT VALUE OF STRIKE
C
      PVK = K*EXP(-R*T)
C
C     EUROPEAN CALL AND PUT
C
      CPRICE = S*ND1 - PVK*ND2
      PPRICE = CPRICE - S + PVK
C
      RETURN
      END
C
C     =============================================
C     CUMULATIVE NORMAL DISTRIBUTION FUNCTION
C     ABRAMOWITZ & STEGUN (1964), FORMULA 26.2.17
C     =============================================
C
      DOUBLE PRECISION FUNCTION CND(X)
      IMPLICIT NONE
      DOUBLE PRECISION X
      DOUBLE PRECISION L, K2, A1, A2, A3, A4, A5
      DOUBLE PRECISION PI
      PARAMETER (PI = 3.141592653589793D0)
      PARAMETER (A1 = 0.31938153D0)
      PARAMETER (A2 = -0.356563782D0)
      PARAMETER (A3 = 1.781477937D0)
      PARAMETER (A4 = -1.821255978D0)
      PARAMETER (A5 = 1.330274429D0)
C
      L = ABS(X)
      K2 = 1.0D0 / (1.0D0 + 0.2316419D0*L)
      CND = 1.0D0 - 1.0D0/SQRT(2.0D0*PI)
     &    * EXP(-L*L/2.0D0)
     &    * (A1*K2 + A2*K2**2 + A3*K2**3
     &    +  A4*K2**4 + A5*K2**5)
C
      IF (X .LT. 0.0D0) CND = 1.0D0 - CND
C
      RETURN
      END