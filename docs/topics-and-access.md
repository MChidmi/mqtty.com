# Topics, access and retained messages

## Topics are private to your account

Each account has its own topic space. `home/kitchen/temp` in your account is not the same topic as `home/kitchen/temp` in anyone else's, and nobody outside your account can read or write yours. You don't need a prefix with your username.

## Designing topics

- Go from general to specific: `home/kitchen/temp`, `home/kitchen/led`, `garden/soil/moisture`.
- Keep one value per topic, as plain text (`21.4`, `on`), or JSON when values belong together.
- Use a separate topic for commands and for the state they cause: `home/kitchen/led` (command) and `home/kitchen/led/state` (state, retained).
- Avoid spaces, and don't start topics with `$`.

## Wildcards

- `+` matches one level: `home/+/temp` gets the temperature of every room.
- `#` matches everything below: `home/#`.

Wildcards are for subscribing. Publishing always names one topic.

## Credential access

| Access | Publish | Subscribe |
|---|---|---|
| Only its own topics (prefix `home/kitchen`) | `home/kitchen` and below | `home/kitchen` and below |
| Its own topics, and read everything | its prefix | all your topics |
| Read only | nothing | all your topics |
| Full access | everything | everything |

A publish outside a credential's access is refused, and the dashboard shows it with ⊘ and the reason. A device that keeps publishing where it may not is cut off. A refused subscription only means the device receives nothing on that topic.

## Retained messages

A message published with the **retain** flag is kept as the topic's last value, and delivered at once to every new subscriber. Use it for states (`on`/`off`, last reading), not for events. Clear one by publishing an empty retained message to its topic, or from the dashboard under **Retained**.

## Last will

A device can register a **last will**: a message the broker publishes for it if it disconnects without saying goodbye, like `home/kitchen/status = offline`. Combine it with a retained `online` on connect, and everyone knows whether the device is alive.
