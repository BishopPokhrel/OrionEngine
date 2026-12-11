namespace OrionEngine
{
    public abstract class OEGameScript
    {
        internal bool IsGameScriptInitialized { get; private set; } = false;

        protected void OE_BEGIN_GAME_SCRIPT()
        {
            IsGameScriptInitialized = true;
        }

        protected void OE_END_GAME_SCRIPT()
        {
            IsGameScriptInitialized = false;
        }

        public virtual void WhenGameScriptCreated()
        {
        }

        public virtual void UpdateLoop()
        {
        }

        public virtual void WhenGameScriptDestroyed()
        {
        }
    }
}
