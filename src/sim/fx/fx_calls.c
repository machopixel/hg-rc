/*
 * The effect records' update and draw routines by name (Fx_Update / Fx_Draw, declared in fx/fx_new.h). A file of its
 * own, so the code that only makes effect records does not link every routine.
 */
#include "fx_switch.h"
#include "fx_new.h"
#include "fx_draw_3.h"
#include "fx_draw_5.h"
#include "fx_draw_6.h"
/* The effect records' update and draw routines by name (W32_REC_UPDATE / W32_REC_DRAW; the original's record held
   the routine's address). Update returns 0 when the effect is over; 0 for the empty number. */
int __cdecl Railgun_Update(FxPtr rec);
int __cdecl Accelerator_Update(FxPtr rec);
int __cdecl Laser_Update(FxPtr rec);
int __cdecl Shockwave_Update(FxPtr rec);
int __cdecl Sparks_Update(FxPtr rec);
int __cdecl SkateDust_Update(FxPtr rec);
int __cdecl Smoke_Update(FxPtr rec);
int __cdecl GrenadeBlast_Update(FxPtr rec);
int __cdecl MissileBlast_Update(FxPtr rec);
int __cdecl Tracer_Update(FxPtr rec);
int __cdecl BounceDust_Update(FxPtr rec);
int __cdecl FootDust_Update(FxPtr rec);
int32_t __cdecl Fx_StepTrailEnd(FxPtr obj);
int32_t __cdecl Fx_StepFollow(FxPtr obj);
int32_t __cdecl Fx_StepFollowWall(FxPtr obj);
int32_t __cdecl Fx_StepDrift(FxPtr obj);
int32_t __cdecl Fx_StepRise(FxPtr obj);
int32_t __cdecl Fx_StepRise2(FxPtr obj);
int32_t __cdecl Fx_StepRise3(FxPtr obj);
int32_t __cdecl Fx_StepDriftColour(FxPtr obj);
int32_t __cdecl Fx_StepDriftLong(FxPtr obj);
int32_t __cdecl Fx_StepDriftJitter(FxPtr obj);
int32_t __cdecl Fx_StepDriftAttached(FxPtr obj);
int32_t __cdecl Fx_StepRise22(FxPtr obj);
int32_t __cdecl Fx_StepMove45(FxPtr obj);
int __cdecl Fx_MoveOrDropA(FxPtr obj);
int __cdecl Fx_MoveOrDropB(FxPtr obj);
int __cdecl Railgun_Draw(FxPtr rec);
int __cdecl Beam_Draw(FxPtr rec);
int __cdecl Beam_DrawB(FxPtr rec);
int __cdecl Shockwave_Draw(FxPtr rec);
int __cdecl Sparks_Draw(FxPtr rec);
int __cdecl SkateDust_Draw(FxPtr rec);
int __cdecl Smoke_Draw(FxPtr rec);
int __cdecl GrenadeBlast_Draw(FxPtr rec);
int __cdecl MissileBlast_Draw(FxPtr rec);
int __cdecl Tracer_Draw(FxPtr rec);
int __cdecl BounceDust_Draw(FxPtr rec);
int __cdecl FootDust_Draw(FxPtr rec);
int __cdecl Fx_IsSet(const void *value);
int __cdecl Fx_DrawBeam(FxPtr obj);
int __cdecl Fx_DrawBeamB(FxPtr obj);
int __cdecl Fx_DrawQuads(FxPtr obj);
int __cdecl Fx_DrawFountain(FxPtr obj);
int __cdecl Fx_DrawQuadsColour(FxPtr obj);
int __cdecl Fx_DrawBurst(FxPtr obj);
int __cdecl Fx_DrawParticleQuads(FxPtr obj);
int __cdecl Render_DrawMarkerQuad(FxPtr obj);
int __cdecl Fx_DrawPixels(FxPtr obj);
int __cdecl Fx_DrawLine(FxPtr obj);
int __cdecl Fx_DrawPoint(FxPtr obj);

int __cdecl Fx_Update(FxUpdateRt routine, FxPtr rec)
{
    switch (routine.id) {
    case RT_Railgun_Update:
        return (int)Railgun_Update(rec);
    case RT_Accelerator_Update:
        return (int)Accelerator_Update(rec);
    case RT_Laser_Update:
        return (int)Laser_Update(rec);
    case RT_Shockwave_Update:
        return (int)Shockwave_Update(rec);
    case RT_Sparks_Update:
        return (int)Sparks_Update(rec);
    case RT_SkateDust_Update:
        return (int)SkateDust_Update(rec);
    case RT_Smoke_Update:
        return (int)Smoke_Update(rec);
    case RT_GrenadeBlast_Update:
        return (int)GrenadeBlast_Update(rec);
    case RT_MissileBlast_Update:
        return (int)MissileBlast_Update(rec);
    case RT_Tracer_Update:
        return (int)Tracer_Update(rec);
    case RT_BounceDust_Update:
        return (int)BounceDust_Update(rec);
    case RT_FootDust_Update:
        return (int)FootDust_Update(rec);
    case RT_Fx_StepTrailEnd:
        return (int)Fx_StepTrailEnd(rec);
    case RT_Fx_StepFollow:
        return (int)Fx_StepFollow(rec);
    case RT_Fx_StepFollowWall:
        return (int)Fx_StepFollowWall(rec);
    case RT_Fx_StepDrift:
        return (int)Fx_StepDrift(rec);
    case RT_Fx_StepRise:
        return (int)Fx_StepRise(rec);
    case RT_Fx_StepRise2:
        return (int)Fx_StepRise2(rec);
    case RT_Fx_StepRise3:
        return (int)Fx_StepRise3(rec);
    case RT_Fx_StepDriftColour:
        return (int)Fx_StepDriftColour(rec);
    case RT_Fx_StepDriftLong:
        return (int)Fx_StepDriftLong(rec);
    case RT_Fx_StepDriftJitter:
        return (int)Fx_StepDriftJitter(rec);
    case RT_Fx_StepDriftAttached:
        return (int)Fx_StepDriftAttached(rec);
    case RT_Fx_StepRise22:
        return (int)Fx_StepRise22(rec);
    case RT_Fx_StepMove45:
        return (int)Fx_StepMove45(rec);
    case RT_Fx_MoveOrDropA:
        return (int)Fx_MoveOrDropA(rec);
    case RT_Fx_MoveOrDropB:
        return (int)Fx_MoveOrDropB(rec);
    }
    return 0;
}

int __cdecl Fx_Draw(FxDrawRt routine, FxPtr rec)
{
    switch (routine.id) {
    case RT_Railgun_Draw:
        return (int)Railgun_Draw(rec);
    case RT_Beam_Draw:
        return (int)Beam_Draw(rec);
    case RT_Beam_DrawB:
        return (int)Beam_DrawB(rec);
    case RT_Shockwave_Draw:
        return (int)Shockwave_Draw(rec);
    case RT_Sparks_Draw:
        return (int)Sparks_Draw(rec);
    case RT_SkateDust_Draw:
        return (int)SkateDust_Draw(rec);
    case RT_Smoke_Draw:
        return (int)Smoke_Draw(rec);
    case RT_GrenadeBlast_Draw:
        return (int)GrenadeBlast_Draw(rec);
    case RT_MissileBlast_Draw:
        return (int)MissileBlast_Draw(rec);
    case RT_Tracer_Draw:
        return (int)Tracer_Draw(rec);
    case RT_BounceDust_Draw:
        return (int)BounceDust_Draw(rec);
    case RT_FootDust_Draw:
        return (int)FootDust_Draw(rec);
    case RT_Fx_IsSet:
        return (int)Fx_IsSet(rec);
    case RT_Fx_DrawBeam:
        return (int)Fx_DrawBeam(rec);
    case RT_Fx_DrawBeamB:
        return (int)Fx_DrawBeamB(rec);
    case RT_Fx_DrawQuads:
        return (int)Fx_DrawQuads(rec);
    case RT_Fx_DrawFountain:
        return (int)Fx_DrawFountain(rec);
    case RT_Fx_DrawQuadsColour:
        return (int)Fx_DrawQuadsColour(rec);
    case RT_Fx_DrawBurst:
        return (int)Fx_DrawBurst(rec);
    case RT_Fx_DrawParticleQuads:
        return (int)Fx_DrawParticleQuads(rec);
    case RT_Render_DrawMarkerQuad:
        return (int)Render_DrawMarkerQuad(rec);
    case RT_Fx_DrawPixels:
        return (int)Fx_DrawPixels(rec);
    case RT_Fx_DrawLine:
        return (int)Fx_DrawLine(rec);
    case RT_Fx_DrawPoint:
        return (int)Fx_DrawPoint(rec);
    }
    return 0;
}
