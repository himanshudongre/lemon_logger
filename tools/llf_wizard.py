#!/usr/bin/env python3
import os
import json
import sys

CONFIG_FILE = os.path.expanduser("~/.llf_config.json")

def main():
    print("🍋 Lemon Logger Configuration Wizard")
    print("====================================")
    
    current_config = {}
    if os.path.exists(CONFIG_FILE):
        try:
            with open(CONFIG_FILE, 'r') as f:
                current_config = json.load(f)
        except:
            pass

    print("\nSelect your LLM Provider:")
    print("1. OpenAI (GPT-4o, etc.)")
    print("2. Google Gemini (Flash, Pro, etc.)")
    print("3. Anthropic (Claude 3)")
    print("4. Ollama (Local)")
    
    choice = input(f"Choice [{current_config.get('provider', 'openai')}]: ").strip()
    
    provider_map = {"1": "openai", "2": "gemini", "3": "anthropic", "4": "ollama"}
    reversed_map = {v:k for k,v in provider_map.items()}
    
    if choice in provider_map:
        provider = provider_map[choice]
    else:
        provider = choice if choice else current_config.get('provider', 'openai')

    # Defaults
    defaults = {
        "openai": "gpt-4o",
        "gemini": "gemini-1.5-flash",
        "anthropic": "claude-3-haiku-20240307",
        "ollama": "llama3"
    }

    # API Key / Host
    api_key = ""
    ollama_host = ""
    
    if provider == "ollama":
        current_host = current_config.get("ollama_host", "http://localhost:11434")
        ollama_host = input(f"Ollama Host [{current_host}]: ").strip() or current_host
    else:
        print(f"\nEnter API Key for {provider}:")
        current_key = current_config.get('api_key', '')
        masked_key = f"{current_key[:4]}...{current_key[-4:]}" if len(current_key) > 8 else ""
        prompt = f"Key [{masked_key}]: " if masked_key else "Key: "
        key_input = input(prompt).strip()
        api_key = key_input if key_input else current_key

        # Model validation (Gemini only for now)
        if provider == "gemini" and api_key and not api_key.startswith("sk-"): # crude check
             pass # Logic remains from previous step, can be expanded for others

    # Model Name
    def_model = defaults.get(provider, "gpt-4o")
    current_model = current_config.get('model', def_model)
    model = input(f"Model Name [{current_model}]: ").strip() or current_model

    # Save
    new_config = {
        "provider": provider,
        "model": model
    }
    if api_key: new_config["api_key"] = api_key
    if ollama_host: new_config["ollama_host"] = ollama_host

    try:
        with open(CONFIG_FILE, 'w') as f:
            json.dump(new_config, f, indent=4)
        print(f"\n✅ Configuration saved to {CONFIG_FILE}")
    except Exception as e:
        print(f"\n❌ Error saving config: {e}")

if __name__ == "__main__":
    main()
